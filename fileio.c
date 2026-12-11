#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"

void strdel(char *line){
    line[strcspn(line, "\n\r")] = '\0';
    return ;
}

int import_file(const char *filename){
    FILE *fp = fopen(filename, "r");
    if(fp == NULL){
        printf("ERR FILE_OPEN\n");
        return -1;
    }
    char line[256];
    int cnt = 0;
    while(fgets(line, sizeof(line), fp) != NULL){
        cnt ++;
        line[strcspn(line, "\r\n")] = '\0';//strcspn return the length of the initial segment of a string that contains none of the characters from a specified set
        char *p1 = strstr(line, "###");
        char *p2 = strstr(p1 + 3, "@@@");
        char *p3 = strstr(p2 + 3, "&&&");
        int len_pid = p1 - line;
        int len_name = p2 - p1 - 3;
        char pid[16], name[32];
        int qnt = 0, ucst = 0;
        for(int i = 0 ; i < len_pid ; i ++){
            pid[i] = line[i];
        }
        pid[len_pid] = '\0';
        for(int i = 0 ; i < len_name ; i ++){
            name[i] = p1[i + 3];
        }
        name[len_name] = '\0';
        char *start = p2 + 3;
        while(*start != '&'){
            qnt *= 10;
            qnt += *start - '0';
            start ++;
        }
        start = p3 + 3;
        while(*start != '\0'){
            ucst *= 10;
            ucst += *start - '0';
            start ++;
        }
        Product *new_p;
        new_p = find_product(pid);
        if(new_p == NULL){
            new_p = new_product(pid, name);
        }
        add_batch(new_p, qnt, ucst);
    }
    fclose(fp);
    return cnt;
}

int save_file(const char *filename){
    FILE *fp = fopen(filename, "w");
    if(fp == NULL) return 0;

    //next_batch
    fprintf(fp, "NEXT_BATCH %d\n", next_batch_id);

    //product
    Product *cur = product_head ;
    int product_num = 0;
    while(cur != NULL){
        product_num ++;
        cur = cur -> next;
    }
    fprintf(fp, "PRODUCTS %d\n", product_num);
    cur = product_head;
    while(cur != NULL){
        fprintf(fp, "%s %d\n", cur->id, cur->price);
        fprintf(fp, "%s\n", cur->name);
        cur = cur -> next;
    }

    //promo
    if(promo.active == 0){
        fprintf(fp, "PROMO 0\n");
    }else{
        fprintf(fp, "PROMO 1\n");
        fprintf(fp, "%s %d %s %d\n", promo.A, promo.n, promo.B, promo.p);
    }

    //totals
    fprintf(fp, "TOTALS %d %d %d\n", revenue, cogs, gift_cost);

    //batches
    int total_batches = 0;
    Product *pcur = product_head;
    while(pcur != NULL){
        Batch *bcur = pcur -> head;
        while(bcur != NULL){
            if(bcur->qnt > 0) total_batches ++;
            bcur = bcur -> next;
        }
        pcur = pcur -> next;
    }
    fprintf(fp, "BATCHES %d\n", total_batches);
    pcur = product_head;
    while(pcur != NULL){
        Batch *bcur = pcur -> head;
        while(bcur != NULL){
            if(bcur->qnt > 0) fprintf(fp, "%s %d %d %d\n",pcur->id, bcur->id, bcur->qnt, bcur->ucst );
            bcur = bcur -> next;
        }
        pcur = pcur -> next;
    }
    fclose(fp);
    return 1;
}

int load_file(const char *filename){
    FILE *fp = fopen(filename, "r");
    if(fp == NULL) return 0;
    free_all();
    while(cart_head != NULL){
        free_cart(cart_head);
    }
    cart_head = NULL;
    promo.active = 0;
    //next batch
    char line[256];
    int n = 0;
    fgets(line, sizeof(line), fp);
    sscanf(line, "NEXT_BATCH %d", &n);
    next_batch_id = n;

    //product
    int count = 0;
    fgets(line, sizeof(line), fp);
    sscanf(line, "PRODUCTS %d", &count);
    for(int i = 0 ; i < count ; i ++){
        char pid[16];
        int price;
        fgets(line, sizeof(line), fp);
        sscanf(line, "%s %d", pid, &price);
        fgets(line, sizeof(line), fp);
        strdel(line);
        Product *p = new_product(pid, line);
        p->price = price;
    }

    //promo
    fgets(line, sizeof(line), fp);
    sscanf(line, "PROMO %d", &promo.active);
    if(promo.active == 1){
        fgets(line, sizeof(line), fp);
        char A[16], B[16];
        int n, p;
        sscanf(line, "%s %d %s %d", A, &n, B, &p);
        strcpy(promo.A, A);
        promo.n = n;
        strcpy(promo.B, B);
        promo.p = p;
    }

    //total
    fgets(line, sizeof(line), fp);
    sscanf(line, "TOTALS %d %d %d", &revenue, &cogs, &gift_cost);

    //batches
    count = 0;
    fgets(line, sizeof(line), fp);
    sscanf(line, "BATCHES %d", &count);
    for(int i = 0 ; i < count; i ++){
        fgets(line, sizeof(line), fp);
        strdel(line);
        char pid[32];
        int batch_id = 0, qnt = 0, ucst = 0;
        sscanf(line, "%s %d %d %d", pid, &batch_id, &qnt, &ucst);
        Product *p = find_product(pid);
        load_add_batch(p, batch_id, qnt, ucst);
    }

    fclose(fp);
    return 1;
}

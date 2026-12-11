#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"

Product *product_head = NULL;
int revenue = 0, cogs = 0, gift_cost = 0;
int next_batch_id = 1;
Promo promo;

void topromo(char *a, char*b, int n, int p){
    promo.active = 1;
    strcpy(promo.A, a);
    strcpy(promo.B, b);
    promo.n = n;
    promo.p = p;
    return ;
}

Product *find_product(const char *pid){
    Product *found = product_head;
    while(found != NULL){
        if(strcmp(found -> id, pid) == 0){
            return found;
        }
        found = found -> next;
    }
    return NULL;
}

Product *new_product(const char *id, const char *name){
    Product *p = malloc(sizeof(Product));
    if(p == NULL) exit(1);
    strcpy(p->id, id);
    strcpy(p->name, name);
    p-> price = -1;
    p->head = NULL;
    p->tail = NULL;
    Product *cur = product_head;
    Product *pre = NULL;
    while(cur != NULL && strcmp(p -> id, cur -> id) >= 0){//p bigger
        pre = cur;
        cur = cur -> next;
    }
    if(pre == NULL){//head
        p -> next = product_head;
        product_head = p;
    }else{//mid and last
        pre -> next = p;
        p -> next = cur;
    }
    return p;
}

void add_batch(Product *p, int qnt, int ucst){
    Batch *b = malloc(sizeof(Batch));
    if(b == NULL) exit(1);
    b -> id = next_batch_id ;
    next_batch_id += 1;
    b ->qnt = qnt;
    b ->ucst = ucst;
    b ->next = NULL;
    if(p -> tail == NULL){
        p -> head = b;
    }else{
        p -> tail -> next = b;
    }
    p -> tail = b;
}

void load_add_batch(Product *p, int batch_id, int qnt, int ucst){
    Batch *b = malloc(sizeof(Batch));
    if(b == NULL) exit(1);
    b -> id =  batch_id;
    b ->qnt = qnt;
    b ->ucst = ucst;
    b ->next = NULL;
    if(p -> tail == NULL){
        p -> head = b;
    }else{
        p -> tail -> next = b;
    }
    p -> tail = b;

}

int find_total_stock(Product *p){
    int total_stock = 0;
    Batch *cur = p ->head;
    while(cur != NULL){
        total_stock += cur -> qnt;
        cur = cur -> next;
    }
    return total_stock;
}

void query_product(const char *pid){
    Product *p = find_product(pid);
    int total_stock = 0;
    if(p == NULL){
        printf("ERR NO_PRODUCT\n");
        return ;
    }else{
        total_stock = find_total_stock(p);
        printf("QUERY %s %s price=", pid, p -> name);
        if(p -> price == -1) printf("none ");
        else printf("%d ", p->price);
        printf("stock=%d\n", total_stock);
        Batch *cur = p -> head;
        cur = p ->head;
        while(cur != NULL){
            printf("  #%d qty=%d cost=%d\n", cur->id, cur->qnt, cur->ucst);
            cur = cur -> next;
        }
    }
    return ;
}

void price_product(const char *pid, int price){
    Product *p = find_product(pid);
    if(p == NULL){
        printf("ERR NO_PRODUCT\n");
    }else{
        p -> price = price;
        printf("OK PRICE %s %d\n", pid, price);
    }
}

void report_product(void){
    printf("REPORT\n");
    Product *cur_p = product_head;
    while(cur_p != NULL){
        Batch *cur_b = cur_p -> head;
        int total_stock = 0;
        int total_value = 0;
        while(cur_b != NULL){
            total_stock += cur_b -> qnt;
            total_value += cur_b -> qnt * cur_b -> ucst;
            cur_b = cur_b -> next;
        }
        if(total_stock > 0){
            printf("  %s stock=%d value=%d\n", cur_p -> id, total_stock, total_value);
        }
        cur_p = cur_p -> next;
    }
    printf("REVENUE %d\n", revenue);
    printf("COGS %d\n", cogs);
    printf("GIFTCOST %d\n", gift_cost);
    printf("PROFIT %d\n", revenue - cogs - gift_cost);
}

void free_first_batch(Product *p){
    Batch *batch = p -> head;
    if(batch == NULL) return ;
    p -> head = batch -> next;
    if(batch == p -> tail) p -> tail = NULL ;
    free(batch);
}

void free_first_product(Product *p){
    if(p == NULL) return ;
    while(p -> head != NULL){
        free_first_batch(p);
    }
    product_head = p -> next;
    free(p);
}

void free_all(){
    while(product_head != NULL){
        free_first_product(product_head);
    }
}

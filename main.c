#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"
int main(void)
{
    char input[256] ;
    promo.active = 0;
    while (fgets ( input, sizeof(input), stdin ) != NULL){
        char *opr ;
        opr = strtok(input, " \n\r");
        if(opr == NULL) continue;
        if(strcmp(opr, "IMPORT") == 0){
            char *filename = strtok(NULL, " \n\r");
            int cnt = import_file(filename);
            if(cnt >= 0) printf("OK IMPORT %d\n", cnt);
        }
        else if(strcmp(opr, "PRICE") == 0){
            char *pid = strtok(NULL, " \n\r");
            char *c_price = strtok(NULL, " \n\r");
            int price = atoi(c_price);
            price_product(pid, price);
        }
        else if(strcmp(opr, "QUERY") == 0){
            char *pid = strtok(NULL, " \n\r");
            query_product(pid);
        }
        else if(strcmp(opr, "REPORT") == 0){
            report_product();
        }
        else if(strcmp(opr, "CART") == 0){
            char *cid = (strtok(NULL, " \n\r"));
            new_cart(cid);
            printf("OK CART %s\n", cid);
        }
        else if(strcmp(opr, "ADD") == 0){
            char *cid = (strtok(NULL, " \n\r"));
            char *pid = (strtok(NULL, " \n\r"));
            int qnt = atoi(strtok(NULL, " \n\r"));
            add_cart(cid, pid, qnt);
        }
        else if(strcmp(opr, "CHECKOUT") == 0){
            char *cid = strtok(NULL, " \n\r");
            checkout_cart(cid);
        }
        else if(strcmp(opr, "PROMO") == 0){
            char *a = strtok(NULL, " \n\r");
            int n = atoi(strtok(NULL, " \n\r"));
            char *b = strtok(NULL, " \n\r");
            int p = atoi(strtok(NULL, " \n\r"));
            topromo(a, b, n, p);
            printf("OK PROMO\n");
        }
        else if(strcmp(opr, "SAVE") == 0){
            char *filename = strtok(NULL, " \n\r");
            if(save_file(filename)== 0){
                printf("ERR FILE_OPEN\n");
            }else{
                printf("OK SAVE\n");
            }
        }
        else if(strcmp(opr, "LOAD") == 0){
            char *filename = strtok(NULL, " \n\r");
            if(load_file(filename) == 0){
                printf("ERR FILE_OPEN\n");
            }else{
                printf("OK LOAD\n");
            }
        }
        else if(strcmp(opr, "QUIT") == 0){
            free_all();
            while(cart_head != NULL){
                free_cart(cart_head);
            }
            printf("BYE\n");
            return 0;
        }
    }
    return 0;
}

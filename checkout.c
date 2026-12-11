#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "store.h"

Cart *cart_head = NULL;

void new_cart(const char *cid){
    Cart *cart = malloc(sizeof(Cart));
    if(cart == NULL) exit(1);
    strcpy(cart -> id, cid);
    cart -> head = NULL;
    cart -> next = cart_head;
    cart_head = cart;
    return ;
}

Cart *find_cart(char *cid){
    Cart *found = cart_head;
    while(found != NULL){
        if(strcmp(cid, found -> id) == 0){
            return found;
        }
        found = found -> next;
    }
    return NULL;
}

CartItem *find_item(char *pid, Cart *cart){
    CartItem *found = cart -> head;
    while(found != NULL){
        if(strcmp(pid, found -> pid) == 0){
            return found;
        }
        found = found -> next;
    }
    return NULL;
}

CartItem *add_new_item(char *pid, int qnt, Cart *cart){
    CartItem *item = malloc(sizeof(CartItem));
    if(item == NULL) exit(1);
    strcpy (item -> pid, pid);
    item -> qnt = qnt;
    CartItem *cur = cart -> head;
    CartItem *pre = NULL;
    while(cur != NULL && strcmp(pid, cur -> pid) > 0){ //if bigger continue to find
        pre = cur;
        cur = cur -> next;
    }
    if(pre == NULL){
        cart -> head = item;
    }else{
        pre -> next = item;
    }
    item -> next = cur;
    return item;
}

void add_cart(char *cid, char *pid, int qnt){
    Cart *cart = find_cart(cid);
    Product *product = find_product(pid);
    if(cart == NULL){
        printf("ERR NO_CART\n");
        return ;
    }
    if(product == NULL){
        printf("ERR NO_PRODUCT\n");
        return ;
    }
    CartItem *item = find_item(pid, cart);
    if(item == NULL){
        item = add_new_item(pid, qnt, cart);
    }else{
        item -> qnt += qnt;
    }
    printf("OK ADD %s %s %d\n", cid, pid, item -> qnt);
    return ;
}

void free_first_item(Cart *cart){
    CartItem *item = cart -> head;
    if(item == NULL) return ;
    cart -> head = item -> next ;
    free(item);
    return ;
}

void free_cart(Cart *cart){
    while(cart->head != NULL){
        free_first_item(cart);
    }
    Cart *cur = cart_head;
    Cart *pre = NULL;
    while(cur != cart){
        pre = cur;
        cur = cur -> next;
    }
    if(pre == NULL){
        cart_head = cur -> next;
    }else{
        pre -> next = cur -> next;
    }
    free(cur);
    return ;
}

bool ispromo(CartItem *item, Cart *cart){
    if(promo.active == 0){
        return false;
    }else{
        CartItem *itemA = find_item(promo.A, cart);
        if(strcmp(item->pid, promo.B) == 0 && itemA != NULL && itemA->qnt >= promo.n){
            return true;
        }
    }
    return false;
}

int count_price (Cart *cart){
    CartItem *item = cart -> head;
    int total = 0;
    while(item != NULL){
        char *pid = item -> pid;
        Product *p = find_product(pid) ;
        if(ispromo(item, cart)){
            int subtotal = (p -> price * item ->qnt * promo.p + 50) / 100;
            total += subtotal;
            printf("  %s x%d @%d *%d%% = %d\n", pid, item->qnt, p->price, promo.p, subtotal);
        }else{
            int subtotal = p -> price * item ->qnt;
            total += subtotal;
            printf("  %s x%d @%d = %d\n", pid, item->qnt, p->price, subtotal);
        }
        item = item -> next;
    }
    return total;
}

int take_stock_count_cost(Cart *cart){
    CartItem *cur = cart -> head;
    int cost = 0;
    while(cur != NULL){
        int want_qnt = cur -> qnt;
        char *pid = cur -> pid;
        Product *p = find_product(pid);
        Batch *b = p->head ;
        while(want_qnt > 0){
            b = p->head;
            int have_qnt = b -> qnt;
            if(want_qnt >= have_qnt){
                cost += have_qnt * b->ucst;
                want_qnt -= have_qnt;
                free_first_batch(p);
            }else{//take all
                cost += want_qnt * b->ucst;
                b->qnt -= want_qnt;
                want_qnt = 0;
                break;
            }
        }
        cur = cur -> next;
    }
    return cost;
}

void checkout_cart(char *cid){
    //step 0 find cart
    Cart *cart = find_cart(cid);
    if(cart == NULL) {
        printf("ERR NO_CART\n");
        return ;
    }

    //step 1 check
    CartItem *cur = cart -> head;
    while(cur != NULL){
        Product *product = find_product(cur -> pid);
        if(product -> price == -1){
            printf("ERR NO_PRICE\n");
            free_cart(cart);
            return ;
        }
        int stock = find_total_stock(product);
        if(stock < cur -> qnt){
            printf("ERR INSUFFICIENT %s\n", cur -> pid);
            free_cart(cart);
            return ;
        }
        cur = cur -> next;
    }
    printf("RECEIPT %s\n", cid);

    //step 2 count price
    int total_price = count_price(cart);
    printf("TOTAL %d\n", total_price);

    //step 3 count cost and deduct inventory
    int total_cost = take_stock_count_cost(cart);
    printf("COST %d\n", total_cost);

    //step 4 gift
    int gift_num = total_price / 1000 ;
    int gift_no_sent = gift_num;
    int this_gift_cost = 0;
    if(gift_num == 0) printf("GIFT none\n");
    else{
        while(gift_no_sent > 0){
            Product *pcur = product_head;
            Product *gift = NULL;
            int best = 0;
            while(pcur != NULL){
                if(pcur->price >= 0 && pcur->head != NULL){
                    int cur_price = pcur-> price;
                    int cur_unst = pcur->head->ucst;
                    int candidate = cur_price - cur_unst;
                    if(gift == NULL || candidate < best){
                        best = candidate;
                        gift = pcur;
                    }
                }
                pcur = pcur -> next;
            }
            if(gift == NULL){
                break;
            }else{
                int c = gift->head->ucst;
                this_gift_cost += c;
                printf("GIFT %s @%d\n",gift->id, c );
                gift->head->qnt --;
                if(gift->head->qnt == 0) free_first_batch(gift);
            }
            gift_no_sent --;
        }
        if(gift_no_sent == gift_num){
            printf("GIFT none\n");
        }
        if(gift_no_sent > 0){
            printf("GIFT_SHORT %d\n", gift_no_sent);
        }
    }

    //step 5 accounting
    int profit = total_price - total_cost - this_gift_cost ;
    printf("PROFIT %d\n", profit);
    revenue += total_price;
    cogs += total_cost;
    gift_cost += this_gift_cost;
    free_cart(cart);
    return ;
}

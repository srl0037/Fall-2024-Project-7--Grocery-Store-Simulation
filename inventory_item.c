#include <stdio.h>
#include <stdbool.h>
#include "inventory_item.h"

void show_inventory_item(struct inventory_item *item){
   if (item != NULL){   
   printf("%12s", item -> prod -> GTIN);
  	printf(" * ");
  	printf("%10s", item -> prod -> name);
  	printf(" * ");
   printf("%.2f", item -> prod -> wholesale);
  	printf(" * ");
   printf("%.2f", item -> retail);
  	printf(" * ");
   printf("%d", item -> quantity);
  	printf(" * ");
   printf("%-s", item -> prod -> description);
   }   
   return;
}

int get_inventory_field(struct inventory_item *item){
   int num = 0;

   while ((num < 1) || (num > 6)) {
      if (item != NULL){
         printf(" 1 - GTIN: %s \n 2 - name: %10s \n 3 - quantity: %2d \n"
                " 4 - wholesale: %4.2f \n 5 - retail: %4.2f \n"
                " 6 - description: %s \n",
            item->prod->GTIN, item->prod->name, item->quantity, 
            item->prod->wholesale, item->retail, item->prod->description );
      }   
      printf("Enter number for field to update: ");
      scanf("%d", &num);
   }   
   return num;
}



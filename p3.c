/*
 * Susannah Lyon
 * MSCS Ready, Module 2, project 3
 * p3.c
 * This program demonstrates the use of:
 * 	- arrays
 * 	- structures
 * 	- pointers
 * 	- functions
 * 	- multi-file programs
 * 	- pre-processor directives #ifndef ... #define .. #endif
 * 	- file i/o
 * 	- menu-based interaction
 */

#include<stdio.h>
#include<stdbool.h>
#include "manager.h"	
#include "customer.h"
#include "product.h"		
#include "utils.h"	 
#include "line_item.h"

const int MAX_PRODUCTS = 1000;
const int MAX_ITEM = 1000;

int main(){
	struct inventory_item* inventory[MAX_PRODUCTS];
	int inv_size = 0;
	bool success;
	char response[10];

	struct line_item *item[MAX_ITEM];
	int order_size = 0;

	initialize(inventory);
	//initialize_order(item);

	show_menu();
	scanf("%s", response);
	printf("\n");

	while (response[0] != 'X' && response[0] != 'x'){ 
      switch(response[0]){
         case 'l':   
         case 'L':  
                     inv_size = load(inventory);
                     break;
         case 'd':   
         case 'D':    
                     display(inventory, inv_size);
                    	cont();
						  	break;
         case 'e':   
         case 'E':   
                     inv_size = edit(inventory, inv_size);
                     break;
         case 's':   
         case 'S':    
                     success = save(inventory, inv_size);
                     if (!success) printf("Save inventory failed.\n");
                     cont();
                     break;
		
			case 'P':
			case 'p':
							// this funct needs to return order size
							order_size = cust_order(inventory, item, order_size, 
								inv_size);
							break;

		default: printf("Not a valid choice.\n");
      }
      show_menu();
      scanf("%s", response);
      printf("\n");
   }  

} 


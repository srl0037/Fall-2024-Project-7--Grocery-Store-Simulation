#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "manager.h"
#include "customer.h"
#include "product.h"
#include "utils.h"
#include "inventory_item.h"
#include "line_item.h"

// theses are all the "P" functs

int add_GTIN(struct inventory_item *inventory[MAX_PRODUCTS],
	struct line_item *item[MAX_ITEM], int order_size, int size);

void view(struct line_item *item[MAX_PRODUCTS], int order_size);

int add_inven_num(struct inventory_item *inventory[MAX_PRODUCTS],
	struct line_item *item[MAX_ITEM], int order_size, int size);

void delete_order_item(struct inventory_item *inventory[MAX_PRODUCTS],
	struct line_item *item[MAX_ITEM], int order_size, int size);

int checkout(struct inventory_item *inventory[MAX_PRODUCTS],
	struct line_item *item[MAX_ITEM], int order_size, int size);

int find(char code[13], struct inventory_item *inventory[MAX_ITEM], int size);


int cust_order(struct inventory_item *inventory[MAX_PRODUCTS],
	struct line_item *item[MAX_ITEM], int order_size, int size){
   char response[80];

   show_cust_menu();
   scanf("%s", response);

// ok, we entered P menu, now here are the options

   while (response[0] !='X'){
      switch(response[0]){
         case 'V':
         case 'v':
						view(item,order_size);
						cont();
						break;
			case 'G':
         case 'g':
                  order_size = add_GTIN(inventory, item, order_size, size);
						cont();
						break;
         case 'I':
         case 'i':
						order_size = add_inven_num(inventory, item, order_size, 
							size);
						break;
         case 'D':
         case 'd':
                  delete_order_item(inventory, item, order_size, size);
						break;
         case 'C':
         case 'c':
						order_size = checkout(inventory, item, order_size, size);
						cont();
						break;
			default: printf("Not a valid choice.\n");

		}
	show_cust_menu();
   scanf("%s", response);
   }
	printf("\n");
	cont();
	return order_size;
}
//issue: asking computer to display the array without allocating the 
//memory first. need to malloc memory for the array of pts to
//struct line_item 

void view(struct line_item *item[MAX_ITEM], int order_size){
	if (order_size == 0){
		printf("\nGrocery order currently empty.\n");
	}
	else{
			printf("\nGrocery order is: \n");
			for (int i=0; i<order_size; i++){
				printf("%d: ", i);
				show_line_item(item[i]);
				printf("\n");
			}
			printf("\n");
		}
	}


int add_GTIN(struct inventory_item *inventory[MAX_PRODUCTS], 
	struct line_item *item[MAX_ITEM], int order_size, int size){

// use the find funct to find the GTIN in the inven_item struct
// allocate the memory to add that item
	char GTIN[13];
	int avail_quant;
	int added_quant;
	char description [80];
	int index;
	
	struct line_item *tempItem;
	struct product *tempPro;
	struct inventory_item *tempInv;
	
	printf("\nPlease enter GTIN of item to be added to grocery order:");
	scanf("%s", GTIN);

	index = find(GTIN, inventory, size);

// if/ese stmt for entered GTIN: was it valid?
	if (index == -1){
		printf("\nGTIN not found in current inventory \n");
	}
	
	else{
		strcpy(description,inventory[index]->prod->description);
		avail_quant = inventory[index]-> quantity;
	
		printf("\nPlease enter quantity in range (1 - %d): ", avail_quant);
		scanf("%d", &added_quant);

		while (added_quant <= 0 || added_quant > avail_quant){
			printf("\nPlease enter quantity in range (1 - %d): "
				, avail_quant);
			scanf("%d", &added_quant);
			}
		printf("\n");

	// now we have to allocate memory for the added item
		tempItem = (struct line_item *) malloc (1* sizeof(struct line_item));
		tempPro = (struct product *) malloc (1* sizeof(struct product));
		tempInv = (struct inventory_item *)
			malloc (1* sizeof(struct inventory_item));

		tempItem->inven = tempInv;
		tempInv->prod = tempPro;
	
		strcpy(tempItem->inven->prod->description, description);
		tempItem->inven->quantity = added_quant;

		item[order_size] = tempItem;
// need to update quantity on inventory as well
		inventory[index]->quantity = (avail_quant-added_quant); //return inven quant

		order_size++;
	}
	return order_size;
}

int add_inven_num(struct inventory_item *inventory[MAX_PRODUCTS],
	struct line_item *item[MAX_ITEM], int order_size, int size){

//ask for the number
// find the corresponding aspect in the inventory array
// malloc memory

	int avail_quant;
	int added_quant;
	char description[80];
	int index;

   struct line_item *tempItem;
   struct product *tempPro;
   struct inventory_item *tempInv;

	printf("\nChoose item from inventory: \n");
	for (int i=0; i<size; i++){
		printf("%d: ", i);
		show_inventory_item(inventory[i]);
		printf("\n");
	}
	printf("Please enter index of item to be added \n");
	scanf("%d", &index);

	//if/else for validity of index
	if (index >= 0 && index < size){
		strcpy(description,inventory[index]->prod->description);
		avail_quant = inventory[index]-> quantity;

		printf("Please enter quantity in range (1 - %d): \n", avail_quant);
		scanf("%d", &added_quant);
	
		while (added_quant <= 0 || added_quant > avail_quant){
			printf("Please enter quantity in range (1 - %d): \n", avail_quant);
			scanf("%d", &added_quant);
		}

		tempItem = (struct line_item *) malloc (1* sizeof(struct line_item));
		tempPro = (struct product *) malloc (1* sizeof(struct product));
   	tempInv = (struct inventory_item *)
      	malloc (1* sizeof(struct inventory_item));

   	tempItem->inven = tempInv;
   	tempInv->prod = tempPro;

   	strcpy(tempItem->inven->prod->description, description);
   	tempItem->inven->quantity = added_quant;

   	item[order_size] = tempItem;

//need to also return the new quant left to inven
		inventory[index]->quantity = (avail_quant-added_quant);
	
   	order_size++;
	}
	else{
		printf("invalid index \n");
	}
	
	return order_size;
}

void delete_order_item(struct inventory_item *inventory[MAX_PRODUCTS],
	struct line_item *item[MAX_ITEM], int order_size, int size){

	int init_quant;
	int returned_quant;
	int index;
	int inven_index;
	char descript[80];
	char deleted [20]= "deleted_item";

	printf("\nCurrent grocery list : \n");
	for (int i=0; i<order_size; i++){
		printf("%d: ", i);
      show_line_item(item[i]);
      printf("\n");
    }
	printf("Please enter index of item to be deleted \n");
	scanf("%d", &index);

	if (index >= 0 && index < size){

//ok so now we have the order list index
//do a string compare between the descrip of the order list and the 
//inven list
//for that inven list item, return the quant

		strcpy(descript, item[index]->inven->prod->description);


		for (int i = 0; i<size; i++){
			if (strcmp(inventory[i]->prod->description, descript)==0){
			inven_index = i;
			}
		}
// adding the deleted item back to inventory
	 	returned_quant = item[index]->inven->quantity;
	 	init_quant = inventory[inven_index]->quantity; 
		inventory[inven_index]->quantity = (returned_quant + init_quant);

	//this goes into if/else stmt int show_line_item to show as deleted
		strcpy(item[index]->inven->prod->description, deleted);
	}

	else {
	printf("invalid index \n");
	}
	return;
}

int checkout(struct inventory_item *inventory[MAX_PRODUCTS],
	struct line_item *item[MAX_ITEM], int order_size, int size){
	
	//print out the item inven
	//store the retial to a variable
	//keep a running tab of the total


	float item_retail;
	float total = 0;
	int quantity;
	float line_price;
	char descript[80];
	int inven_index;

	printf("\nChecking out:  \n");

	for (int i = 0; i<order_size; i++){
		// need to find the inventory item in array with that retial value

		strcpy(descript, item[i]->inven->prod->description);
		for (int j = 0; j<size; j++){
      	if (strcmp(inventory[j]->prod->description, descript)==0){
         inven_index = j;
      	}   
   	} 

		quantity = item[i]->inven->quantity;
		item_retail = inventory[inven_index]->retail;
		line_price = (quantity * item_retail);

		printf("%d:  %2d of %25s @ %4.2f = %5.2f \n", i, quantity, descript, item_retail,
			line_price);
		total += line_price;
	}
	printf("===================================================\n");
	printf("Total:                                      $%.2f\n", total);
	printf("===================================================\n");

	order_size = 0;
	return order_size;
}


#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "manager.h"
#include "product.h"
#include "utils.h"
#include "inventory_item.h"

int add_item(struct inventory_item  *inventory[MAX_PRODUCTS], int size);
void edit_item(struct inventory_item  *inventory[MAX_PRODUCTS], int size);
void delete_item(struct inventory_item  *inventory[MAX_PRODUCTS], int size);
int find(char code[13], struct inventory_item *inventory[MAX_PRODUCTS], int size);

void display(struct inventory_item  *inventory[MAX_PRODUCTS], int size){

   printf("Current inventory: \n");
   printf("---------------------------------------------------------------"\
      "----------\n");
   printf("# -    GTIN      *    name    *wsale *retail*qty * description      \n");
   printf("---------------------------------------------------------------"\
      "----------\n");
  
  for (int i=0; i<size; i++){
		printf("%d - ", i);
		show_inventory_item(inventory[i]);
		printf("\n");
	  }

   printf("---------------------------------------------------------------"\
      "----------\n");

	return;
}

int edit(struct inventory_item  *inventory[MAX_PRODUCTS], int size){
	char response[80];

   show_edit_menu();
	scanf("%s", response);

   while (response[0] != 'X'){
      switch(response[0]){
         case 'A':
         case 'a':
                  size = add_item (inventory, size);
        				cont();	
						break;

			case 'E':
         case 'e':
                  edit_item(inventory, size);
						break; 
         case 'D':
         case 'd':
                 	delete_item(inventory, size);
						break;

         case 'X':
         case 'x':
                  show_menu();
         default: printf("Not a valid choice.\n");						
	
		}
	show_edit_menu();
	scanf("%s", response);
	}
	
	return size;
}

int load(struct inventory_item  *inventory[MAX_PRODUCTS]){
	char inven_fname [80];
	FILE *fp;
	FILE *outfile;
	int counter = 0;
   char GTIN[13];
   char name[13];
   float wholesale;
   float retail;
   char description[80];
   int quantity;
   char line[81];
	struct inventory_item *tempInv;
	struct product *tempPro;

   printf("Please enter name of inventory file: ");
   scanf("%s", inven_fname);

	if (!(fp = fopen(inven_fname,"r"))){
		fprintf(stderr, "failed opening file %s\n", inven_fname);
		exit(1);
		}


	while (fscanf(fp,"%s %s %f %f %d %s", GTIN, name, &wholesale, &retail, 
		&quantity, description) !=EOF){
		
		tempInv = (struct inventory_item *) malloc
			(1* sizeof (struct inventory_item));
		tempPro = (struct product *) malloc (1 * sizeof(struct product));
	
		tempInv -> prod = tempPro;
		
		strcpy(tempInv -> prod->GTIN, GTIN);
		strcpy(tempInv -> prod ->name, name);
		tempInv -> prod ->wholesale = wholesale;
		tempInv -> retail = retail;
		tempInv -> quantity= quantity;
		strcpy(tempInv -> prod->description, description);

		inventory[counter++] = tempInv;
		}

	fclose(fp);

	return counter;
}

bool save(struct inventory_item  *inventory[MAX_PRODUCTS], int size){
   char inven_fname [80];
   FILE *outfile;
   
	printf("Please enter name of inventory file: ");
   scanf("%s", inven_fname);

	if (!(outfile = fopen(inven_fname, "w"))){
      fprintf(stderr, "failed opening file output.txt \n");
		exit(1);
   }

   for (int i=0; i<size; i++){
		fprintf(outfile, "%s \t %s \t  %.2f \t %.2f \t %d \t %s\n",
			inventory[i]->prod->GTIN,
			inventory[i]-> prod ->name, inventory[i]->prod ->wholesale,
			inventory[i]-> retail, inventory[i]-> quantity,
			inventory[i]-> prod->description);
      }
   fclose(outfile);

	return true;
}

int add_item(struct inventory_item  *inventory[MAX_PRODUCTS], int size){
	char GTIN [13];
	float wholesale;
	char name[30];
	float retail;
	int quantity;
	char description [80];
	struct inventory_item *tempInv;
	struct product *tempProd;

	tempInv = (struct inventory_item *) 
		malloc (1 * sizeof(struct inventory_item));
	tempProd = (struct product *) malloc (1 * sizeof(struct product));
  	
	printf("Please enter values for new item \n");
  	printf("name: ");
  	scanf("%s", name);
  	printf("GTIN: ");
  	scanf("%s",GTIN);
	printf("wholesale price: ");
   scanf("%f", &wholesale);
   printf("retail price: ");
   scanf("%f", &retail);
  	printf("description : ");
  	scanf("%s", description);
	printf("quantity: ");
	scanf("%d", &quantity);
	
	tempInv -> prod = tempProd;
		
	strcpy(tempInv -> prod->GTIN, GTIN);
	strcpy(tempInv -> prod ->name, name);
	tempInv -> prod ->wholesale = wholesale;
	tempInv -> retail = retail;
	tempInv -> quantity= quantity;
	strcpy(tempInv -> prod->description, description);

	inventory[size] = tempInv;
	size++;

	return size; 
}

void edit_item(struct inventory_item  *inventory[MAX_PRODUCTS], int size){
	int field_index;
	char code[13];
	int index;

	printf("Enter GTIN of item to edit: \n");
	scanf("%s", code);

	index = find(code, inventory, size);
	
	if (index == -1){
		printf("This GTIN was not found\n");
	}

	field_index = get_inventory_field(inventory[index]);

	switch(field_index){
		case 1: 	printf("Please enter a new GTIN: ");
					scanf("%s", inventory[index] -> prod -> GTIN);
					break;

		case 2: 	printf("Please enter a new name: ");
					scanf("%s", inventory[index] -> prod -> name);
					break;

		case 3: 	printf("Please enter a new quantity: ");
					scanf("%d",&inventory[index] -> quantity);
					break;

		case 4: 	printf("Please enter a new wholesale price: ");
					scanf("%f", &inventory[index] -> prod -> wholesale);
					break;

		case 5: 	printf("Please enter a new retail price: ");
					scanf("%f", &inventory[index] -> retail);
					break;

		case 6: 	printf("Please enter a new description: ");
					scanf ("%s", inventory[index] -> prod -> description);
					break;

		default:	printf("Invalid choice returned from menu \n");
	}
	cont();
	return;
}

int find(char code[13], struct inventory_item *inventory[MAX_PRODUCTS],
	int size){
	
	int index = -1;
	
	for (int i = 0; i<size; i++){
			if (strcmp(inventory[i]->prod->GTIN, code) == 0){
				return(i);
			}
	} 

	return index;
}

void delete_item(struct inventory_item  *inventory[MAX_PRODUCTS],
	int size){
	
	char GTIN[13];
	int index;
	char code[13];
	
	printf("Enter GTIN of item to delete: ");
	scanf("%s",code);
	printf("\n");

	index = find(code, inventory, size);
	
	if (index == -1){
		printf("The GTIN entered was not found\n");
	}

	else{	
		inventory[index] = inventory [size];
		inventory[size] = NULL;
	}
	cont();
	return;	
}


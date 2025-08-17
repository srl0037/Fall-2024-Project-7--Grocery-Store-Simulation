#ifndef INVENTORY_ITEM_H
#define INVENTORY_ITEM_H
#include <stdio.h>
#include "product.h"

struct inventory_item {
 struct product *prod; 	// product information
 float retail;        	// retail price 
 int quantity;				
};

void show_inventory_item(struct inventory_item *item);
int get_inventory_field(struct inventory_item *item);

#endif 


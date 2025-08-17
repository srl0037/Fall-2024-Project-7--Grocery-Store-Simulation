#ifndef LINE_ITEM_H
#define LINE_ITEM_H
#include <stdio.h>
#include "product.h"
#include "inventory_item.h"

struct line_item{
	struct inventory_item *inven; //pointer to an inventory item
	int quantity;                 //quantity

};


void show_line_item(struct line_item *item);
void initialize_order(struct line_item * item[]);

#endif

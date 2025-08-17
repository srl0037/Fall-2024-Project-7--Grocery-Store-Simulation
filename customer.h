#include <stdio.h>
#include <stdlib.h>
#ifndef CUSTOMER_H
#define CUSTOMER_H
#include "product.h"
#include "inventory_item.h"
#include "line_item.h"

extern const int MAX_PRODUCTS;
extern const int MAX_ITEM;

int cust_order(struct inventory_item *inventory[MAX_PRODUCTS],
	struct line_item *item[MAX_ITEM], int order_size, int size);
#endif

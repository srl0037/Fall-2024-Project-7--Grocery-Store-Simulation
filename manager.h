#include <stdio.h>
#include <stdlib.h>
#ifndef MANAGER_H
#define MANAGER_H
#include "product.h"
#include "inventory_item.h"

extern const int MAX_PRODUCTS;

void display (struct inventory_item  *inventory[MAX_PRODUCTS], int size);

int edit(struct inventory_item  *inventory[MAX_PRODUCTS], int size);

int load(struct inventory_item  *inventory[MAX_PRODUCTS]);

bool save(struct inventory_item  *inventory[MAX_PRODUCTS], int size);
#endif


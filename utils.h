#ifndef UTILS_H
#define UTILS_H
#include "inventory_item.h"

extern const int MAX_PRODUCTS;
extern const int MAX_ITEMS;

void cont();

void initialize(struct inventory_item * inv[]);

void show_menu();

void show_edit_menu();

void show_cust_menu();

#endif



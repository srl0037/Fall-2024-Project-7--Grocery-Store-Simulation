#include <stdio.h>
#include <stdbool.h>
#include "line_item.h"
#include <string.h>

void show_line_item(struct line_item *item){
	char deleted[20] = "deleted_item";

// need an if/else stmt to manage deleted item vs empty order
	if (item ==NULL){
		printf("Grocery order currently empty.");
	}

	if (strcmp(item->inven->prod->description, deleted) == 0){
		printf(" -- Deleted -- ");
		}

	else{
		printf("%d", item->inven->quantity);
		printf(" of ");
		printf("%-s ", item->inven->prod->description);
	}
	return;
}

void initalize_order (struct line_item *item []){

}

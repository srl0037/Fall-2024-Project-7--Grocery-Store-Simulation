#include <stdio.h>
#include "inventory_item.h"
#include "utils.h"


void cont(){
	char resp_char[3]; 
	
	printf("Press any key to continue ");
  	scanf("%s", resp_char);
	printf("\n");
  
   return;
}


void initialize(struct inventory_item * inv[]){

}


void show_menu(){

	printf("*************************************\n");
	printf("*                                   *\n");
	printf("* Enter the desired menu choice:    *\n");
	printf("*                                   *\n");
	printf("* Store Manager operations:         *\n");
	printf("*   L - Load inventory file         *\n");
	printf("*   D - Display inventory list      *\n");
	printf("*   E - Edit inventory              *\n");
	printf("*   S - Save inventory file         *\n");
	printf("*                                   *\n");
	printf("*                                   *\n");
	printf("* Customer operations:              *\n");
	printf("*   P - Place grocery order         *\n");
	printf("*                                   *\n");
	printf("*   X - exit                        *\n");
	printf("*************************************\n");
	printf("Choice: ");
   return;
}

void show_edit_menu(){

	printf("*-----*-----*-----*-----*-----*----*\n");
	printf("*                                  *\n");
	printf("* * Inventory Editing Operations * *\n");
	printf("*      Enter menu choice:          *\n");
	printf("*                                  *\n");
	printf("*   A - Add new item               *\n");
	printf("*   E - Edit item content          *\n");
	printf("*   D - Delete item                *\n");
	printf("*                                  *\n");
	printf("*   X - return to main menu        *\n");
	printf("*                                  *\n");
	printf("***********************************\n\n");
	printf("Choice: ");
   return;
}

void show_cust_menu(){

	printf("*-----*-----*-----*-----*-----*----*\n");
	printf("*                                  *\n");
	printf("*  *  * Customer Order Menu *  *   *\n");
	printf("*                                  *\n");
	printf("*     * Enter menu choice *        *\n");
	printf("*                                  *\n");
	printf("*   V - View current order         *\n");
	printf("*   G - Add by GTIN                *\n");
	printf("*   I - Add by inventory index     *\n");
	printf("*   D - Delete item                *\n");
	printf("*   C - Checkout                   *\n");
	printf("*   X - Exit                       *\n");
	printf("***********************************\n\n");
	printf("Choice: ");



}



#ifndef PRODUCT_H
#define PRODUCT_H
#include <stdio.h>

struct product{
 char GTIN[13];		// product UPC
 char name[30];		// product short name
 float wholesale;     // wholesale price
 char description[80];// product description
};

#endif 


p3:	p3.o manager.o customer.o inventory_item.o line_item.o utils.o p3.c
	gcc -Wall manager.o customer.o inventory_item.o line_item.o utils.o p3.c -o p3

manager.o:	manager.c manager.h
	gcc -Wall -c manager.c

customer.o: customer.c customer.h
	gcc -Wall -c customer.c

inventory_item.o:	inventory_item.c inventory_item.h
	gcc -Wall -c inventory_item.c

line_item.o: line_item.c line_item.h
	gcc -Wall -c line_item.c

utils.o:	utils.c utils.h
	gcc -Wall -c utils.c

clean:	
	rm *.o; rm p3

#include <stdio.h>
#include "linked_list.h"

PortList* createEmptyList()
{
	PortList* list =(PortList*) calloc(1, sizeof(PortList));
	if (list == NULL)
	{
		printf("allocation failed!\n");
		return NULL;
	}

	list->head = NULL;
	return list;
}
Port* createNewPort(Port* port)
{
	Port* new_node = (Port*)malloc(sizeof(Port));
	if (new_node == NULL)
	{
		printf("allocation failed! \n");
		return NULL;
	}
	new_node->num = port->num;
	new_node->portType = port->portType;
	new_node->status = port->status;
	new_node->p2car = port->p2car;
	new_node->tin = port->tin;
	new_node->next = NULL;
	return new_node;
}
int isListEmpty(Port* list)
{
	if (list == NULL)
	{
		return 1;//is empty
	}
	return 0;//not empty
}
PortList* addtoList(PortList* list, Port* port)
{
	Port* new_port = createNewPort(port);
	if (isListEmpty(list->head) == 1)
	{
		list->head = new_port;
		list->head->next = NULL;
		return list;
	}
	else
	{
		Port* curr = list->head;

		//the case where the first place after the head is empty.
		while (curr != NULL)
		{
			if (curr->next == NULL)
			{
				curr->next = new_port;
				return list;
				
			}
			curr = curr->next;
		}
	}
	
}
Port* remove_from_list(PortList* list,Port* port)
{
	Port* to_remove = NULL;
	Port* curr = NULL;
	Port* tmp = NULL;

	//in case of a empty list
	if (isListEmpty(list) == 1)
	{
		printf("list is empty!\n");
		return	NULL;
	}

	//removing a node from the middle
	curr = list->head;// save the head
	while (curr != NULL)
	{
		if (curr == port)
		{
			to_remove = curr;//catch the node to remove
			curr->next = NULL;
			return to_remove;
		}
		curr = curr->next;
	}

}
int isportinList(PortList* list, Port* port)
{
	if (list->head == NULL)
	{
		return 0;
	}
	Port* temp = list->head;
	while (temp != NULL)
	{
		if (temp->num == port->num)
			return 1;
		else
			return 0;
	}
}
void  print_list(PortList* list)
{
	int count = 0;
	Port* head = list->head;

	while (list->head != NULL)
	{
		count++;
		list->head = list->head->next;
	}
	list->head = head;
	Port* tmp = head;

	for (int i = 0; i < count; i++)
	{
		printf("%d", head->num);
		head = list->head->next;
	}
	head = tmp;
}






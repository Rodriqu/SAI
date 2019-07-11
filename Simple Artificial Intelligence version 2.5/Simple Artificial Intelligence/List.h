#pragma once

class Node;

struct List
{
	Node * node;
	List * next = 0;

	~List() { delete node; delete next; }
};

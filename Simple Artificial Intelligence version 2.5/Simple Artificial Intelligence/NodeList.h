#pragma once
#include "List.h"
#include <vector>

class NodeList
{
private:
	List * First = 0;
public:
	void NewNode();
	void NewNode(int size, float *weights, int index);

	void NewNodes(int quantity);

	List * getFirst();
	List * getLast();
	
	List * operator[](int index);
	
	void Update();
	void UpdateFrom(int index);

	void setValueFromFirst(const std::vector <float> & v);

	float getValueFromLast();

	int getSize();

	~NodeList();
};
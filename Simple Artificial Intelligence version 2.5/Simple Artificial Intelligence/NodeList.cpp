#include "NodeList.h"
#include "Node.h"

//-------------------------------------------------------------------------------------------------------------------------------------------

void NodeList::NewNode()
{
	if (First == 0)
	{
		First = new List;
		First->node = new Node;
	}
	else
	{
		List * temp = getLast();
		temp->next = new List;
		temp->next->node = new Node;
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void NodeList::NewNode(int size, float *weights, int index)
{
	if (First == 0)
	{
		First = new List;
		First->node = new ComputingNode(size, weights, (*this)[index]);
	}
	else
	{
		List * temp = getLast();
		temp->next = new List;
		temp->next->node = new ComputingNode(size, weights, (*this)[index]);
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void NodeList::NewNodes(int quantity)
{
	if (First == 0 && quantity > 0)
	{
		NewNode();
		quantity--;
	}

	for (int i = 0; i < quantity; i++)
		NewNode();
}

//-------------------------------------------------------------------------------------------------------------------------------------------

List * NodeList::getFirst()
{
	return First;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

List * NodeList::getLast()
{
	List * temp = First;
	while (temp->next != 0)
	{
		temp = temp->next;
	}

	return temp;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

List * NodeList::operator[](int index)
{
	List * temp = First;
	for (int i = 0; i < index; i++)
	{
		temp = temp->next;
		if (temp == 0) return 0;
	}
	return temp;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void NodeList::Update()
{
	List * temp = First;
	while (temp != 0)
	{
		temp->node->Update();
		temp = temp->next;
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void NodeList::UpdateFrom(int index)
{
	List * temp = (*this)[index];
	while (temp != 0)
	{
		temp->node->Update();
		temp = temp->next;
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void NodeList::setValueFromFirst(const std::vector <float> & v)
{
	List * temp = First;
	
	for (int i = 0; i < v.size(); i++)
	{
		temp->node->setValue(v[i]);
		temp = temp->next;
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------

float NodeList::getValueFromLast()
{
	return getLast()->node->getValue();
}

//-------------------------------------------------------------------------------------------------------------------------------------------

int NodeList::getSize()
{
	List * temp = First;

	int size = 0;
	while (temp != 0)
	{
		temp = temp->next;
		size++;
	}

	return size;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

NodeList::~NodeList()
{
	delete First;
}
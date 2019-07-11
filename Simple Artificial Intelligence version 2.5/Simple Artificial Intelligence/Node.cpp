#include "Node.h"

//-------------------------------------------------------------------------------------------------------------------------------------------

void Node::setValue(float v)
{
	Value = v;
}

//-------------------------------------------------------------------------------------------------------------------------------------------

ComputingNode::ComputingNode(int size, float *weights, List * pointing) : Size(size), Weights(weights), ConnectedNodes(pointing)
{
}

//-------------------------------------------------------------------------------------------------------------------------------------------

void ComputingNode::Update()
{
	Value = 0.f;

	List *temp = ConnectedNodes;

	for (int i = 0; i < Size; i++)
	{
		Value += Weights[i] * temp->node->getValue();
		temp = temp->next;
	}
	
//	if (Value > 0.f) Value = 1.f;
//	else if (Value == 0.f) Value = 0.f;
//	else Value = -1.f;

	//if (Value > 0.f) Value = 1.f;
	//else Value = 0.f;


}

//-------------------------------------------------------------------------------------------------------------------------------------------

const float & Node::getValue() const
{
	return Value;
}
#pragma once
#include "NodeList.h"


class Node
{
protected:
	float Value = 1.f;
public:
	virtual void Update() {}

	virtual void setValue(float v);
	const float & getValue() const;
};

class ComputingNode : public Node
{
private:
	const int Size;
	const float *Weights;
	List *ConnectedNodes;
public:
	ComputingNode(int size, float *weights, List * pointing);

	void Update();

	virtual void setValue(float v) {}
};
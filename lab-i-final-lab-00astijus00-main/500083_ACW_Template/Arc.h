#pragma once

#include "TransportMode.h"

class Node;

class Arc {
public:
	Arc(Node* startNode, Node* endNode, TransportMode::Mode mode);
	~Arc();

	Node* GetStartNode() const;
	Node* GetEndNode() const;
	TransportMode::Mode GetTransportMode() const;
	
	double GetDistance();

private:
	Node* m_startNode;
	Node* m_endNode;
	TransportMode::Mode m_transportMode;
	double m_distance;
};
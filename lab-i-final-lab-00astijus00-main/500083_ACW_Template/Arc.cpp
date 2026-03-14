#include "Arc.h"
#include "Node.h" 
#include "Utility.h"

Arc::Arc(Node* startNode, Node* endNode, TransportMode::Mode mode)
	: m_startNode(startNode), m_endNode(endNode), m_transportMode(mode) {
	m_distance = Utility::arcLength(
		m_startNode->GetLatitude(), m_startNode->GetLongitude(),
		m_endNode->GetLatitude(), m_endNode->GetLongitude()
	);
}

Arc::~Arc() {
	// Destructor logic if needed
	// Note: Nodes should not be deleted here as they are managed by Navigation
}

Node* Arc::GetStartNode() const {
	return m_startNode;
}

Node* Arc::GetEndNode() const {
	return m_endNode;
}

TransportMode::Mode Arc::GetTransportMode() const {
	return m_transportMode;
}

double Arc::GetDistance() {
	return m_distance;
}

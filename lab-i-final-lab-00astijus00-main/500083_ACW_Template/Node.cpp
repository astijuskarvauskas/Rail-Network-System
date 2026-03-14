#include "string"
#include "Node.h"

Node::Node(std::string name, int nodeRef, 
	double lon, double lat, 
	double xCoord, double yCoord)
{
	m_name = name;
	m_nodeRef = nodeRef;
	m_longitude = lon;
	m_latitude = lat;
	m_xCoord = xCoord;
	m_yCoord = yCoord;
}

Node::~Node()
{
	// what to put here??
}

std::string Node::GetName() const
{
	return m_name;
}

int Node::GetRef() const
{
	return m_nodeRef;
}


double Node::GetLongitude() const
{
	return m_longitude;
}

double Node::GetLatitude() const
{
	return m_latitude;
}

double Node::GetXCoord() const
{
	return m_xCoord;
}

double Node::GetYCoord() const
{
	return m_yCoord;
}

std::vector<Arc*>& Node::GetArcs()
{
	return m_arcs;
}

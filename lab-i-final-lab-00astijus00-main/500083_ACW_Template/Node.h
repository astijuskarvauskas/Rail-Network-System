#pragma once

#include <string>
#include <vector>

class Arc;

class Node
{

public:
	Node(std::string name, int nodeRef, 
		double lon, double lat, 
		double xCoord, double yCoord);

	~Node();

	std::string GetName() const;
	int GetRef() const;

	double GetLongitude() const;
	double GetLatitude() const;
	double GetXCoord() const;
	double GetYCoord() const;
	
	std::vector<Arc*>& GetArcs();

private:
	std::string m_name;

	int m_nodeRef;
	
	double m_xCoord;
	double m_yCoord;
	
	double m_longitude;
	double m_latitude;

	std::vector<Arc*> m_arcs;
};
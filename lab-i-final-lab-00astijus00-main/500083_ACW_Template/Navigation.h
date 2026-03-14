#pragma once

#include <fstream>
#include <string>
#include "TransportMode.h"
#include <vector>

class Navigation final
{
	std::ofstream _outFile;

public:
	Navigation();
	~Navigation();

	bool BuildNetwork(const std::string& fileNamePlaces, const std::string& fileNameLinks);
	bool ProcessCommand(const std::string& commandString);

	void MaxDist();
	void MaxLink();
	void FindDist(int startNode, int endNode);
	void FindNeighbour(int nodeRef);
	void Check(TransportMode::Mode mode, const std::vector<int>& refs);
};
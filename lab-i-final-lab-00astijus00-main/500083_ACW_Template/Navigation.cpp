#include <iostream>
#include <iomanip>
#include <sstream>
#include <unordered_map>

#include "Navigation.h"
#include "Utility.h"
#include "Node.h"
#include "TransportMode.h"
#include "Arc.h"
#include <unordered_set>
#include <queue>

std::unordered_map<int, Node*> nodes;

std::ofstream _outFile("Output.txt");

Navigation::Navigation() : _outFile("Output.txt") {
	// Add your code here
}

Navigation::~Navigation() {
	// Add your code here
}

bool Navigation::ProcessCommand(const std::string& commandString) {
	std::istringstream inString(commandString);
	std::string command;
	inString >> command;

	// Add your code here

	_outFile << commandString << std::endl;

	if (command == "MaxDist") {
		MaxDist();
		return true;
	}
	else if (command == "FindDist") {
		int fromRef, toRef;

		if (!(inString >> fromRef >> toRef)) return false;

		FindDist(fromRef, toRef);
		return true;
	}
	else if (command == "MaxLink") {
		MaxLink();
		return true;
	}
	else if (command == "FindNeighbour") {
		int nodeRef;
		if (!(inString >> nodeRef)) return false;
		FindNeighbour(nodeRef);
		return true;
	}
	else if (command == "Check")
	{
		std::string modeStr;
		if (!(inString >> modeStr)) return false;

		TransportMode::Mode mode = TransportMode::stringToMode(modeStr);

		std::vector<int> refs;
		int ref;
		while (inString >> ref) refs.push_back(ref);
		if (refs.size() < 2) return false;

		Check(mode, refs);
		_outFile << '\n';
		return true;
	}

	return false;
}

bool Navigation::BuildNetwork(const std::string &fileNamePlaces, const std::string &fileNameLinks) {
	std::ifstream finPlaces(fileNamePlaces);
	std::ifstream finLinks(fileNameLinks);
	if (finPlaces.fail() || finLinks.fail()) 
		return false;

	// ****** Add your code here *******

	std::string line;

	// looping through 'Places.csv' line by line
	while (std::getline(finPlaces, line))
	{
		// seperating out key values by comma
		std::stringstream ss(line);
		std::string name, idStr, latStr, lonStr;

		std::getline(ss, name, ',');
		std::getline(ss, idStr, ',');
		std::getline(ss, latStr, ',');
		std::getline(ss, lonStr, ',');
	
		// converting these 
		int refCode = std::stoi(idStr);
		double lat = std::stod(latStr);
		double lon = std::stod(lonStr);
		double x, y;
		Utility::LLtoUTM(lon, lat, x, y);

		Node* newNode = new Node(name, refCode, lon, lat, x, y);
		
		// using node ref code as map key here for fast lookups later
		nodes[refCode] = newNode;
	}

	finPlaces.close();

	while (std::getline(finLinks, line))
	{
		std::stringstream ss(line);
		std::string startNodeStr, endNodeStr, modeStr;

		std::getline(ss, startNodeStr, ',');
		std::getline(ss, endNodeStr, ',');
		std::getline(ss, modeStr, ',');

		int startNodeRef = std::stoi(startNodeStr);
		int endNodeRef = std::stoi(endNodeStr);
		TransportMode::Mode mode = TransportMode::stringToMode(modeStr);

		Node* startNode = nodes[startNodeRef];
		Node* endNode = nodes[endNodeRef];

		if (nodes.find(startNodeRef) != nodes.end() && nodes.find(endNodeRef) != nodes.end())
		{
			Arc* newArc = new Arc(startNode, endNode, mode);

			startNode->GetArcs().push_back(newArc);
			endNode->GetArcs().push_back(newArc);
		}
		else return false;
	}

	finLinks.close();

	return true;
}

void Navigation::FindDist(int startNodeRef, int endNodeRef)
{	
	// Input eg: FindDist 9361783 11391765
	// Output eg: Selby Rail, Howden Rail, 13.531

	if (nodes.find(startNodeRef) == nodes.end() || nodes.find(endNodeRef) == nodes.end()) {
		_outFile << "Error: Node " << startNodeRef << " not found" << std::endl;
		return;
	}

	double startLat = nodes[startNodeRef]->GetLatitude();
	double startLon = nodes[startNodeRef]->GetLongitude();
	double endLat = nodes[endNodeRef]->GetLatitude();
	double endLon = nodes[endNodeRef]->GetLongitude();

	double distance = Utility::arcLength(
		nodes[startNodeRef]->GetLatitude(), nodes[startNodeRef]->GetLongitude(),
		nodes[endNodeRef]->GetLatitude(), nodes[endNodeRef]->GetLongitude()
	);

	_outFile << std::fixed << std::setprecision(6)
		<< nodes[startNodeRef]->GetName() << ","
		<< nodes[endNodeRef]->GetName() << ","
		<< distance << std::endl;

	_outFile << "\n";
}

void Navigation::MaxDist()
{
	double maxDist = 0.0;

	Node* startNode = nullptr;
	Node* endNode = nullptr;

	for (const auto& pair : nodes)
	{
		for (const auto& pair2 : nodes)
		{
			if (pair.first != pair2.first) 
			{
				double distance = Utility::arcLength(
					pair.second->GetLatitude(), pair.second->GetLongitude(),
					pair2.second->GetLatitude(), pair2.second->GetLongitude()
				);

				if (distance >= maxDist)
				{
					maxDist = distance;
					startNode = pair.second;
					endNode = pair2.second;
				}
			}
		}
	}

	_outFile << startNode->GetName() << "," <<
		endNode->GetName() << "," <<
		std::fixed << std::setprecision(6) << maxDist
		<< std::endl;

	_outFile << "\n";
}

void Navigation::MaxLink()
{
	double maxLink = 0.0;
	Arc* maxArc = nullptr;
	for (const auto& pair : nodes)
	{
		for (const auto& arc : pair.second->GetArcs())
		{
			if (arc->GetDistance() > maxLink)
			{
				maxLink = arc->GetDistance();
				maxArc = arc;
			}
		}
	}

	if (!maxArc)
	{
		std::cout << "No arcs found." << std::endl;
	}
	else {
		_outFile << maxArc->GetStartNode()->GetName() << ","
			<< maxArc->GetEndNode()->GetName() << ","
			<< std::fixed << std::setprecision(6) << maxLink
			<< std::endl;
	}

	_outFile << "\n";
}

void Navigation::FindNeighbour(int nodeRef)
{
	if (nodes.find(nodeRef) == nodes.end()) { return; }
	
	Node* node = nodes[nodeRef];
	
	for (const auto& arc : node->GetArcs())
	{
		Node* neighbour = nullptr;

		if (arc->GetStartNode()->GetRef() == nodeRef) {
			neighbour = arc->GetEndNode();
		}
		else if (arc->GetEndNode()->GetRef() == nodeRef) {
			neighbour = arc->GetStartNode();
		}
		if (!neighbour) continue;
		
		_outFile << neighbour->GetRef() << std::endl;
	}
	_outFile << "\n";
}

void Navigation::Check(TransportMode::Mode mode, const std::vector<int>& refs) {

	if (refs.size() < 2) exit;



	for (std::size_t i = 0; i + 1 < refs.size(); ++i)
	{
		int fromRef = refs[i];
		int toRef = refs[i + 1];

		if (fromRef == toRef) {
			continue; // no need to check if same node
		}

		// 1. node look‑ups that do not insert nulls
		auto itFrom = nodes.find(fromRef);
		auto itTo = nodes.find(toRef);
		if (itFrom == nodes.end() || itTo == nodes.end()) {
			_outFile << fromRef << ',' << toRef << ",FAIL\n";
			break;
		}

		Node* from = itFrom->second;
		Node* to = itTo->second;

		bool ok = false;

		// 2. scan every arc that leaves `from`
		for (Arc* arc : from->GetArcs())
		{
			if (!arc) continue;            

			// neighbour must be `to`
			if (arc->GetEndNode() != to && arc->GetStartNode() != to) continue;

			TransportMode::Mode arcMode = arc->GetTransportMode();

			// maybe put this in helper class?
			switch (mode) {
				case TransportMode::Mode::Rail:
					ok = (arcMode == TransportMode::Mode::Rail);
					break;

				case TransportMode::Mode::Ship:
					ok = (arcMode == TransportMode::Mode::Ship);
					break;

				case TransportMode::Mode::Bus:
					ok = (arcMode == TransportMode::Mode::Bus ||
						arcMode == TransportMode::Mode::Rail ||
						arcMode == TransportMode::Mode::Ship);
					break;

				case TransportMode::Mode::Car:
					ok = (arcMode == TransportMode::Mode::Car ||
						arcMode == TransportMode::Mode::Bus ||
						arcMode == TransportMode::Mode::Ship);
					break;

				case TransportMode::Mode::Bike:
					ok = (arcMode == TransportMode::Mode::Bike ||
						arcMode == TransportMode::Mode::Car ||
						arcMode == TransportMode::Mode::Bus ||
						arcMode == TransportMode::Mode::Ship ||
						arcMode == TransportMode::Mode::Rail);
					break;

				case TransportMode::Mode::Foot:
					ok = true;    // foot can use any arc
					break;
				}

				if (ok) break;        // found a legal arc, stop scanning
		}

		_outFile << fromRef << ',' << toRef << ',' << (ok ? "PASS" : "FAIL") << '\n';
		if (!ok) break;    
	}
}


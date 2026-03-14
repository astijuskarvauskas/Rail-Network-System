#pragma once
#include <string>

class TransportMode
{

public:
	enum class Mode
	{
		Foot,
		Bike,
		Car,
		Bus,
		Rail,
		Ship,
		Invalid
	};

	static Mode stringToMode(const std::string modeStr) {
		if (modeStr == "Foot") return Mode::Foot;
		else if (modeStr == "Bike") return Mode::Bike;
		else if (modeStr == "Car") return Mode::Car;
		else if (modeStr == "Bus") return Mode::Bus;
		else if (modeStr == "Rail") return Mode::Rail;
		else if (modeStr == "Ship") return Mode::Ship;
		else return Mode::Invalid;
	}
};
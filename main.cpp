#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <string>
#include <limits>
#include <unordered_map>
#include <queue>
#include <functional>



#include "GraphFactory.hpp"
#include "NodeList.hpp"


static bool lexRailNetwork(std::vector<std::string>& cityName) {
	std::string filename = "railnetwork.txt";
	std::string line;
	std::ifstream myfile(filename);
	std::string word;

	if (!myfile.is_open()) {
		std::cout << "failed to open " << filename << '\n';
		return false;
	}
	else
	{
		int numLine = 0; 
		while (getline(myfile, line)) {	
			numLine++;
			if (line.empty()) continue;

			std::istringstream iss(line);
			if (!(iss >> word)) return false;
			if (word == "Node")
			{
				std::string city, extra;

				if (!(iss >> city)) {
					std::cout << numLine << " Pas le bon format pour la ville" << "\n";
					return false;
				}
				if ((iss >> extra)) {
					std::cout << "Error on line " << numLine << ": unexpected extra element \"" << extra << "\"\n";
					return false;
				}
				if (std::find(cityName.begin(), cityName.end(), city) != cityName.end()) {
					std::cout << "Error on line " << numLine << ": duplicate city name\n";
					return false;
				}
				cityName.push_back(city);
			}
			if ( word == "Rail")
			{
				std::string linkA, linkB, extra;
				double lenghtKm, speedLimit;

				if (!(iss >> linkA >> linkB >> lenghtKm >> speedLimit)) {
					std::cout << numLine << " Invalid line format\n";
					return false;
				}
				if ((iss >> extra)) {
					std::cout << "Error on line " << numLine << ": unexpected extra element \"" << extra << "\"\n";
					return false;
				}
			}
		}
	}

	return true;
}


bool isTrainValid(const std::string& s) {
	if (s.length() != 7) return false;
	if (s.compare(0, 5, "Train") != 0) return false;

	char last1 = s[5];
	char last2 = s[6];

	if (!std::isupper(last1) || !std::isupper(last2)) return false;
	if (last1 == last2) return false;

	return true;
}

bool isCityKnown(const std::vector<std::string>& cityname, const std::string& city, int lineNumber) {
	if (std::find(cityname.begin(), cityname.end(), city) == cityname.end()) {
		std::cout << "Error on line " << lineNumber << ": unknown city name \"" << city << "\"\n";
		return false;
	}
	return true;
}


bool hourFormatValid(std::string& s) {
	std::istringstream iss(s);
	int h;
	char sep;
	int min;

	if (!(iss >> h >> sep >> min)) return false;
	if (h < 0 || h > 23) 
		return false;
	if (min < 0 || min > 59) 
		return false;
	if (sep != 'h') return false;

	return true;
}


static bool train_composition(std::vector<std::string>& cityName) {
	std::string filename = "train_composition.txt";
	std::string line;
	std::ifstream myfile(filename);

	if (!myfile.is_open()) {
		std::cout << "failed to open " << filename << '\n';
		return false;
	}
	else
	{
		int numLine = 0;
		while (getline(myfile, line)) {
			numLine++;
			if (line.empty()) continue;

			std::istringstream iss(line);
			std::string word;
			if (!(iss >> word)) {
				std::cout << numLine << "First error" << "\n";
				return false;
			}

			int weight;
			float coef, max_acceleration, max_brake_force;
			std::string dep_station, arrival_station, hour_dep, duration;

			if (!(iss >> weight >> coef >> max_acceleration >> max_brake_force >> dep_station >> arrival_station >> hour_dep >> duration)) {
				std::cout << numLine << "second error" << "\n";
				return false;
			}

			std::string extra;
			if (iss >> extra) {
				std::cout << numLine << "Error extra" << "\n";
				return false;
			}
			if (!isTrainValid(word)){
				std::cout << "Error on line " << numLine << ": Invalid ID '" << word << "'. Must be exactly 7 chars, start with 'Train', end with two different uppercase letters (e.g., 'TrainAB').\n";
				return false;
			}

			if (!isCityKnown(cityName, dep_station, numLine)) return false;
			if (!isCityKnown(cityName, arrival_station, numLine)) return false;
			if (!hourFormatValid(hour_dep) || !hourFormatValid(duration)) {
				std::cout << "Error on line " << numLine << ": Invalid hour or duration format. Format must be HHhMM (e.g., 14h00)." << std::endl;
				return false;
			}
		}
	}
	return true;
}


static void	loadRailNetworkFromFile() {
	std::string filename = "railnetwork.txt";
	std::string line;
	std::ifstream myfile(filename);
	std::string word;

	if (!myfile.is_open()) {
		std::cout << "failed to open " << filename << '\n';
		return ;
	}
	else
	{
		while(getline(myfile, line)) {
			if (line.empty()) continue;

			std::string TYPE;
			std::istringstream iss(line);
			iss >> TYPE;

			if (TYPE == "Node") {
				std::string name;
				iss >> name;
				NodeList::getInstance().addNode(GraphFactory::createNode(name));
			}
			else if (TYPE == "Rail") {
				std::string startNode, endNode;
				float lengthKm, limit_speed;
				iss >> startNode >> endNode >> lengthKm >> limit_speed;

				Node*  tmp = NodeList::getInstance().findNodeName(startNode);
				Node* neighbor = NodeList::getInstance().findNodeName(endNode);
				if (!tmp || !neighbor) return ;
				tmp->addEge(GraphFactory::createEdge(neighbor, lengthKm, limit_speed));
				neighbor->addEge(GraphFactory::createEdge(tmp, lengthKm, limit_speed));
			}
		}
	}
}

void	init_dist_to_int_max() {
	// Initialisation distance de tous les Node a INT_MAX
	int max_int = std::numeric_limits<int>::max();
	std::unordered_map<std::string, double> distance;
	std::unordered_map<std::string, std::string> prev;

	std::string dep = "CityA";
	for (auto el : NodeList::getInstance().allNodes()) {
		if (el->getName() != dep) // tous les cityA(dep) seront remplacer par la variable type Node, de Depart du Train
		distance.emplace(el->getName(), max_int);
	}
	distance.emplace(dep, 0);
	for (const auto& pair : distance) {
		std::cout << pair.first << " → " << pair.second << " km\n";
	}

		std::cout << "--------------------------------------------------\n\n";

	using PQItem = std::pair<double, Node*>;
	std::priority_queue<PQItem, std::vector<PQItem>, std::greater<PQItem>> Q;

	Node*  startNode = NodeList::getInstance().findNodeName(dep);
	Q.push({0.0, startNode});

	while (!Q.empty()) {
		double dist = Q.top().first;
		Node* current = Q.top().second;
		Q.pop();

		if (dist > distance[current->getName()])
			continue;

		if (current->getName() == "CityB")
			break;

		for (auto el : current->getAllEdges()) {
			Node* neighbor = el->getNeighbor();
			double newDist = dist + el->getLenghtKM();

			if (newDist < distance[neighbor->getName()]) {
				distance[neighbor->getName()] = newDist;
				prev[neighbor->getName()] = current->getName();
				Q.push({newDist, neighbor});
			}
		}
	}

for (std::unordered_map<std::string, double>::const_iterator it = distance.begin();
	it != distance.end(); ++it)
{
const std::string& key = it->first;
double dist = it->second;

std::unordered_map<std::string, std::string>::const_iterator itPrev = prev.find(key);
std::string previous;
if (itPrev != prev.end()) {
	previous = itPrev->second;
} else {
	previous = "None";
}

std::cout << key
			<< " | distance: " << dist
			<< " | prev: " << previous
			<< std::endl;
}



}





int main() {

	std::vector<std::string> noDouble;

	if (!lexRailNetwork(noDouble))
		return 1;
	if (!train_composition(noDouble))
		return 1;
	noDouble.clear();


	loadRailNetworkFromFile();
	// -------------------------------------------------- LOGIQUE ALGO ICI ---------------------------------------------------------

	std::cout << "--------------------------------------------------\n";


	init_dist_to_int_max();




	return 0;
}


/* TO DO



*/


/* NOTE

[CityA ------------------------------------------------------ RailNodeA]
			longueur rail = 15
			vitesse max sur cette rail = 250

			le poid du train en ton = 80
			friction du train = 0.05
			force accelleration du train = 356.0
			max freinage = 30.0


			Temps =   Distance / Vitesse
*/

// TrainAB 80 0.05 356.0 30.0 CityA CityB 14h10 00h10
// TrainAC 60 0.05 412.0 40.0 CityA CityC 14h20 00h10
// TrainBA 40 0.05 356.0 30.0 CityA CityB 14h24 00h10


// Node CityA
// Node CityB
// Node CityC
// Node RailNodeA
// Node RailNodeB
// Node RailNodeC
// Node RailNodeD
// Node RailNodeE
// Node RailNodeF
// Node RailNodeG
// Rail CityA RailNodeA 15.0 250.0
// Rail RailNodeA RailNodeB 20.0 250.0
// Rail RailNodeB RailNodeC 13.0 175.0
// Rail RailNodeC CityB 5.0 150.0
// Rail CityB RailNodeD 7.0 150.0
// Rail RailNodeD RailNodeE 12.0 200.0
// Rail RailNodeE CityC 6.0 150.0
// Rail CityA RailNodeF 6.0 150.0
// Rail RailNodeF RailNodeG 17.0 250.0
// Rail RailNodeG CityC 17.0 250.0
// Rail RailNodeA RailNodeD 23.02 250.0
// Rail RailNodeA RailNodeE 19.0 250.0
// Rail RailNodeA RailNodeG 6.7 150.0
// Rail RailNodeB RailNodeD 20.24 225.0
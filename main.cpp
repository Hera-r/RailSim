#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <string>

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



int main() {

	// std::string tmp = "CityA RailNodeA 15.0 250.0";

	std::vector<std::string> noDouble;

	if (!lexRailNetwork(noDouble))
		return 1;

	if (!train_composition(noDouble))
		return 1;
	noDouble.clear();
	std::string filename = "railnetwork.txt";
	std::string line;
	std::ifstream myfile(filename);
	std::string word;

	if (!myfile.is_open()) {
		std::cout << "failed to open " << filename << '\n';
		return 1;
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
				if (!tmp || !neighbor) return 1;
				tmp->addEge(GraphFactory::createEdge(neighbor, lengthKm, limit_speed));
				neighbor->addEge(GraphFactory::createEdge(tmp, lengthKm, limit_speed));
			}
		}
	}


	std::vector<Node*> tab = NodeList::getInstance().allNodes();
	for (size_t i = 0; i < tab.size(); i++) {
		std::vector<Edge*> edges = tab[i]->getAllEdges();
		std::cout << "Sommet: " << tab[i]->getName() << "\n";

		for (size_t j = 0; j < edges.size(); j++) {
			std::cout << edges[j]->getNeighbor()->getName() << "\n";
		}
	}

	// t_sommet n1, n2, n3;

	// n1.id = 0;
	// n1.name = "CityA";
	// n1.trainName = "T-leo";

	// n2.id = 1;
	// n2.name = "RailNodeA";
	// n2.trainName = "T-Go";

	// n3.id = 2;
	// n3.name = "RailNodeF";
	// n3.trainName = "T-No";

	// t_edge e1, e2, e3;

	// e1.idVoisin = n2.id;
	// e1.km = 15.0;
	// e1.limit_speed = 250.0;

	// e2.idVoisin = n3.id;
	// e2.km = 6.0;
	// e2.limit_speed = 150.0;


	// n1.voisin.push_back(e1);
	// n1.voisin.push_back(e2);


	return 0;
}


/* TO DO

- Parsing
- Une fois que le parsing est fait, on creer tous les Nodes (Villes ou Rails)
- Apres on rajoute chaque voisin (edge des sommets)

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
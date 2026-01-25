#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <string>
#include <set>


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
		int numeLine = 0;
		while (getline(myfile, line)) {	
			numeLine++;
			if (line.empty()) continue;

			std::istringstream iss(line);
			if (!(iss >> word)) return false;
			if (word == "Node")
			{
				std::string city, extra;

				if (!(iss >> city)) {
					std::cout << numeLine << " Pas le bon format pour la ville" << "\n";
					return false;
				}
				if ((iss >> extra)) {
					std::cout << "Error on line " << numeLine << ": unexpected extra element \"" << extra << "\"\n";
					return false;
				}
				if (std::find(cityName.begin(), cityName.end(), city) != cityName.end()) {
					std::cout << "Error on line " << numeLine << ": duplicate city name\n";
					return false;
				}
				cityName.push_back(city);
			}
			if ( word == "Rail")
			{
				std::string linkA, linkB, extra;
				double lenghtKm, speedLimit;

				if (!(iss >> linkA >> linkB >> lenghtKm >> speedLimit)) {
					std::cout << numeLine << " Invalid line format\n";
					return false;
				}
				if ((iss >> extra)) {
					std::cout << "Error on line " << numeLine << ": unexpected extra element \"" << extra << "\"\n";
					return false;
				}
			}
		}
	}

	return true;
}



typedef struct	s_edge 
{
	int			idVoisin;
	float 		km;
	float 		limit_speed;
} 				t_edge;


typedef struct	s_sommet 
{
	int					id;
	std::string			trainName;
	std::string			name;
	std::vector<t_edge>	voisin;
} 					t_sommet;


int main() {

	// std::string tmp = "CityA RailNodeA 15.0 250.0";
	// if (checkLineValid(tmp))
	// 	std::cout << "valid" << "\n";
	// else
	// 	std::cout << "not valid" << "\n";

	std::vector<std::string> noDouble;

	if (lexRailNetwork(noDouble))
		std::cout << "DONE" << "\n";

	t_sommet n1, n2, n3;

	n1.id = 0;
	n1.name = "CityA";
	n1.trainName = "T-leo";

	n2.id = 1;
	n2.name = "RailNodeA";
	n2.trainName = "T-Go";

	n3.id = 2;
	n3.name = "RailNodeF";
	n3.trainName = "T-No";

	t_edge e1, e2, e3;

	e1.idVoisin = n2.id;
	e1.km = 15.0;
	e1.limit_speed = 250.0;

	e2.idVoisin = n3.id;
	e2.km = 6.0;
	e2.limit_speed = 150.0;


	n1.voisin.push_back(e1);
	n1.voisin.push_back(e2);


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
​

*/

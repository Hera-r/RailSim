#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <string>



static bool my_isalpha(std::string str_) {
	for (size_t i = 0; i < str_.length(); ++i) {
		if (!isalpha(static_cast<unsigned char>(str_[i])))
			return false;
	}
	return true;
}


bool my_isdigit(const std::string& str) {
	std::istringstream iss(str);
	float f;
	iss >> f;

	return iss.eof() && !iss.fail();
}


static bool checkLineValid(const std::string& s) {
	const int SIZE_TAB_VALID = 4;
	std::string str_ = s;
	std::vector<std::string> tokens;
	std::string delimiter = " ";
	size_t pos = 0;
	std::string token;

	while ((pos = str_.find(delimiter)) != std::string::npos) {
		token = str_.substr(0, pos);
		tokens.push_back(token);
		str_.erase(0, pos + delimiter.length());
	}

	tokens.push_back(str_);
	// stocker dans une map key: Node or Rail - Value: vector


	std::cout << "Size tab: " << tokens.size() << "\n";

	if (tokens.size() != SIZE_TAB_VALID)
		return false;
	if (!my_isalpha(tokens[0]) && !my_isalpha(tokens[1]))
		return false;
	if (!my_isdigit(tokens[2]) && !my_isdigit(tokens[3]))
		return false;
	tokens.clear();

	return true;
}


static bool parsing_file() {
	std::string line;
	std::ifstream myfile ("example.txt");

	if (myfile.is_open())
	{
		getline (myfile,line);
		if (line.substr(0, 4) != "Node" && my_isalpha(line.substr(5))) {
			std::cout << "error file" << "\n";
			return false;
		}
		while ( getline (myfile,line) )
		{
			if (line.substr(0,4) == "Node")
				std::cout <<line.substr(5) << "\n";
			if (line.substr(0, 4) != "Node" && line.substr(0, 4) != "Rail")
				return false;
			if (line.substr(0, 4) == "Rail" && !checkLineValid(line.substr(5)))
				return false;
		}

		myfile.close();
	}
	else std::cout << "Unable to open file";

	return 0;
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


	if (parsing_file()) {
	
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

	}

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
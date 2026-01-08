#include <iostream>
#include <vecto>




typedef struct	s_edge 
{
	int			idVoisin;
	float 		km;
	float 		limit_speed;
} 				t_edge;


typedef struct	s_sommet 
{
	int					id;
	int					trainID;
	std::string			name;
	std::vector<t_edge>	voisin;
} 					t_sommet;


int main() {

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
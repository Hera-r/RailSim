#ifndef EDGE_HPP
#include EDGE_HPP



class Edge {
private:
	int			idVoisin;
	float 		lenghtKm;
	float 		limit_speed;

public:
	Edge(int _idVoisin, float _lenghtKm, float _limit_speed) 
	: idVoisin(_idVoisin), lenghtKm(_lenghtKm), limit_speed(_limit_speed) {}
	~Edge() {}

	float getLenghtKM() { return lenghtKm; }
	float getLimitSpeed() { return limit_speed; }
};

#endif
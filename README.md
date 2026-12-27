# RailSim

Railway network simulator in C++11. Post Common Core project -- 42 School.

## Description

RailSim models a railway network made up of stations and rail segments. The program simulates the simultaneous movement of multiple trains on this network, taking into account their physical characteristics (mass, friction, acceleration force, braking force) and the speed limits imposed by each segment.

The simulator includes:

- A pathfinding algorithm (Dijkstra) to determine the optimal route between two stations.
- An overtaking system between trains to avoid collisions.
- A random event generator (slowdown on a rail, delay at a station).
- One output file per trip, detailing the state of the train on the network minute by minute.

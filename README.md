# RailSim

Simulateur de réseau ferroviaire en C++11.
Projet post Common Core -- Ecole 42.

---

## Description

RailSim modélise un réseau ferroviaire composé de gares et de segments de rail.
Le programme simule le déplacement simultané de plusieurs trains sur ce réseau
en tenant compte de leurs caractéristiques physiques (masse, frottement,
force d'accélération, force de freinage) et des limites de vitesse imposées
par chaque segment.

Le simulateur intègre :
- Un algorithme de recherche de chemin (Dijkstra) pour déterminer
  l'itinéraire optimal entre deux gares.
- Un système de dépassement entre trains pour éviter les collisions.
- Un générateur d'événements aléatoires (ralentissement sur un rail,
  retard en gare).
- La production d'un fichier de résultat par trajet, détaillant
  minute par minute l'état du train sur le réseau.

## Compilation

```
make
```

Requiert un compilateur compatible C++11. Le Makefile compile avec
`-Wall -Wextra -Werror`.

## Utilisation

```
./simulation <fichier_réseau> <fichier_trains>
./simulation --help
```

Exemple :

```
./simulation railnetwork.txt train_composition.txt
```

## Format des fichiers d'entrée

### Réseau ferroviaire

```
Node CityA
Node CityB
Node RailNodeA
Rail CityA RailNodeA 15.0 250.0
```

Chaque ligne est soit un `Node` (point du réseau), soit un `Rail`
(segment reliant deux noeuds, avec longueur en km et vitesse limite en km/h).

### Composition des trains

```
TrainAB 80 0.05 356.0 30.0 CityA CityB 14h10 00h10
```

Champs dans l'ordre : nom, poids (tonnes), coefficient de frottement,
force max d'accélération (kN), force max de freinage (kN), gare de départ,
gare d'arrivée, heure de départ (HHhMM), durée d'arrêt en gare (HHhMM).

## Fichiers de sortie

Un fichier `NomTrain_HeureDépart.result` est généré pour chaque train.
Format :

```
Train : TrainAB
Final travel time : 00h32

[00h01] - [     CityA][ RailNodeA] - [41.06km] - [Speed up] - [x][ ][ ][ ]...
```

## Architecture

```
header/         En-têtes (.hpp)
src/            Sources (.cpp)
Makefile        Compilation
railnetwork.txt Exemple de réseau
train_composition.txt  Exemple de trains
```

Design patterns utilisés : Singleton (NodeList), Factory (GraphFactory),
State (ITrainState), Observer (EventGenerator).

---

# RailSim (EN)

Railway network simulator in C++11.
Post Common Core project -- Ecole 42.

---

## Description

RailSim models a railway network composed of stations and rail segments.
The program simulates the simultaneous movement of multiple trains on the
network, taking into account their physical characteristics (weight, friction,
acceleration force, brake force) and the speed limits imposed by each segment.

The simulator includes:
- A pathfinding algorithm (Dijkstra) to determine the optimal route
  between two stations.
- An overtaking system between trains to avoid collisions.
- A random event generator (speed reduction on a rail, station delay).
- A per-travel output file, detailing the train state minute by minute
  on the network.

## Build

```
make
```

Requires a C++11 compatible compiler. The Makefile compiles with
`-Wall -Wextra -Werror`.

## Usage

```
./simulation <network_file> <train_file>
./simulation --help
```

Example:

```
./simulation railnetwork.txt train_composition.txt
```

## Input file format

### Rail network

```
Node CityA
Node CityB
Node RailNodeA
Rail CityA RailNodeA 15.0 250.0
```

Each line is either a `Node` (network point) or a `Rail`
(segment linking two nodes, with length in km and speed limit in km/h).

### Train composition

```
TrainAB 80 0.05 356.0 30.0 CityA CityB 14h10 00h10
```

Fields in order: name, weight (metric tons), friction coefficient,
max acceleration force (kN), max brake force (kN), departure station,
arrival station, departure time (HHhMM), stop duration at stations (HHhMM).

## Output files

A `TrainName_DepartureTime.result` file is generated for each train.
Format:

```
Train : TrainAB
Final travel time : 00h32

[00h01] - [     CityA][ RailNodeA] - [41.06km] - [Speed up] - [x][ ][ ][ ]...
```

## Architecture

```
header/         Headers (.hpp)
src/            Sources (.cpp)
Makefile        Build system
railnetwork.txt Example network
train_composition.txt  Example trains
```

Design patterns used: Singleton (NodeList), Factory (GraphFactory),
State (ITrainState), Observer (EventGenerator).
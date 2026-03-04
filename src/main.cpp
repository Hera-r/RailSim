#include <cstring>
#include <iostream>
#include <string>

#include "FileParser.hpp"
#include "Simulation.hpp"

static void printUsage(const std::string &progName) {
  std::cout << "Usage: " << progName
            << " <rail_network_file> <train_composition_file>\n";
  std::cout << "       " << progName << " --help\n";
}

static void printHelp() {
  std::cout << "RailSim - Railway Network Simulation\n\n";

  std::cout
      << "Usage: ./simulation <rail_network_file> <train_composition_file>\n\n";

  std::cout << "Rail network file format:\n";
  std::cout << "  Each line must be one of:\n";
  std::cout
      << "    Node <CityName>           - Defines a node in the network\n";
  std::cout << "    Rail <NodeA> <NodeB> <LengthKm> <SpeedLimit>\n";
  std::cout << "                              - Defines a rail segment between "
               "two nodes\n\n";

  std::cout << "  Example:\n";
  std::cout << "    Node CityA\n";
  std::cout << "    Node CityB\n";
  std::cout << "    Node RailNodeA\n";
  std::cout << "    Rail CityA RailNodeA 15.0 250.0\n";
  std::cout << "    Rail RailNodeA CityB 20.0 200.0\n\n";

  std::cout << "Train composition file format:\n";
  std::cout << "  Each line describes a train:\n";
  std::cout << "    <Name> <Weight> <Friction> <MaxAccel> <MaxBrake> <DepCity> "
               "<ArrCity> <DepTime> <StopDuration>\n\n";

  std::cout << "  Fields:\n";
  std::cout << "    Name          - 7 chars: 'Train' + 2 different uppercase "
               "letters (e.g., TrainAB)\n";
  std::cout << "    Weight        - Weight in metric tons\n";
  std::cout << "    Friction      - Coefficient of friction\n";
  std::cout
      << "    MaxAccel      - Maximum acceleration force in kilonewtons\n";
  std::cout << "    MaxBrake      - Maximum brake force in kilonewtons\n";
  std::cout
      << "    DepCity       - Departure station (must be a declared Node)\n";
  std::cout
      << "    ArrCity       - Arrival station (must be a declared Node)\n";
  std::cout
      << "    DepTime       - Departure time in HHhMM format (e.g., 14h10)\n";
  std::cout << "    StopDuration  - Stop duration at each station in HHhMM "
               "format (e.g., 00h10)\n\n";

  std::cout << "  Example:\n";
  std::cout << "    TrainAB 80 0.05 356.0 30.0 CityA CityB 14h10 00h10\n\n";

  std::cout << "Output:\n";
  std::cout << "  For each train, a file named "
               "<TrainName>_<DepartureTime>.result is created\n";
  std::cout << "  containing the full travel log.\n";
}

int main(int argc, char *argv[]) {

  if (argc == 2 && std::strcmp(argv[1], "--help") == 0) {
    printHelp();
    return 0;
  }

  if (argc != 3) {
    printUsage(argv[0]);
    return 1;
  }

  std::string networkFile = argv[1];
  std::string trainFile = argv[2];

  NetworkParser networkParser;
  if (!networkParser.parse(networkFile))
    return 1;

  std::cout << "Network loaded: " << networkParser.getCityNames().size()
            << " nodes" << std::endl;

  TrainParser trainParser;
  trainParser.setCityNames(networkParser.getCityNames());
  if (!trainParser.parse(trainFile))
    return 1;

  std::cout << "Trains loaded: " << trainParser.getTrains().size() << " trains"
            << std::endl;
  std::cout << "--------------------------------------------------"
            << std::endl;

  Simulation sim;
  for (size_t i = 0; i < trainParser.getTrains().size(); ++i)
    sim.addTrain(trainParser.getTrains()[i]);

  sim.run();

  return 0;
}
#include "Graph.hpp"
#include "DFS.hpp"
#include "EulerTour.hpp"
#include <iostream>
#include <fstream>
#include <string>

int main(){
  std::string rutaArchivo = "examples/tree1.txt";
  std::string entrada;
  std::getline(std::cin, entrada);
  if(!entrada.empty()){
    rutaArchivo = entrada;
  }
}

#include <cassert>
#include "terrain.h"

// Constructor
Terrain::Terrain()
  : ttype(PLAIN) {}
Terrain::Terrain(TerrainType ttype)
  : ttype(ttype) {}

std::string Terrain::getSymbol() {
  switch (ttype) {
  case PLAIN:
      return "  ";
  case MOUNTAIN:
      return "/\\";
  case OCEAN:
      return "~~";
  case SWAMP:
      return "\\/";
  }

  // assert(false);
  return "";
}
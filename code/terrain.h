#ifndef TERRAIN_H_INCLUDED
#define TERRAIN_H_INCLUDED

#include <string>

// TerrainType
enum TerrainType {PLAIN, MOUNTAIN, OCEAN, SWAMP};

class Terrain {
public:
    Terrain();
    Terrain(TerrainType ttype);

    std::string getSymbol();

private:
    TerrainType ttype;
};

#endif // TERRAIN_H_INCLUDED

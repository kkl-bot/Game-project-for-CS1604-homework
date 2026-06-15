#ifndef FIELD_H_INCLUDED
#define FIELD_H_INCLUDED

#include "Grid.h"
#include "terrain.h"
#include "unit.h"

/* Battle field */
class Field {
public:
    // Constructor
    Field(int h, int w);
    // Destructor
    ~Field();
    //set terrain and unit
    void setTerrain(int row, int col, TerrainType ttype);
    void setUnit(int row, int col, Unit* u);

    // Get the height and width of the field
    size_t getHeight() const;
    size_t getWidth() const;

    // Get the unit at row and col
    Unit* getUnit(int row, int col) const;

    // Get the terrain at row and col
    Terrain getTerrain(int row, int col) const;

    // Move a unit to a different coordinate
    // Return false if the target coordinate is already occupied
    bool moveUnit(int srow, int scol, int trow, int tcol);

    // Remove a unit from the field
    void removeUnit(int row, int col);

private:
    // Store the units
    Grid<Unit*> units;
    // Store the terrains
    Grid<Terrain> terrains;
};

#endif // FIELD_H_INCLUDED

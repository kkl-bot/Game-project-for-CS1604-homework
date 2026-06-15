#include <cassert>
#include "field.h"

// Constructor
Field::Field(int h, int w)
    : units(h, w, nullptr), terrains(h, w, Terrain()) {}


// Destructor
// Reclaim all the units
Field::~Field()
{
    for (size_t i = 0; i < units.numRows(); i++)
    for (size_t j = 0; j < units.numCols(); j++)
        if (units[i][j] != nullptr)
            delete units[i][j];
}

// Get the height of the field
size_t Field::getHeight() const
{
    return units.numRows();
}

// Get the width of the field
size_t Field::getWidth() const
{
    return units.numCols();
}

// Get the unit at row and col
Unit* Field::getUnit(int row, int col) const
{
    assert (units.inBounds(row, col));

    return units[row][col];
}

// Get the terrain at row and col
Terrain Field::getTerrain(int row, int col) const
{
    return terrains[row][col];
}


bool Field::moveUnit(int srow, int scol, int trow, int tcol)
{
    assert (units.inBounds(srow, scol));
    assert (units.inBounds(trow, tcol));

    if (srow == trow && scol == tcol)
        return true;

    if (units[trow][tcol] != nullptr)
        return false;

    Unit* u = units[srow][scol];
    units[srow][scol] = nullptr;
    units[trow][tcol] = u;
    if (u != nullptr)
        u->setCoord(trow, tcol);

    return true;
}

void Field::removeUnit(int row, int col)
{
    assert (units.inBounds(row, col));
    if (units[row][col] != nullptr) {
        delete units[row][col];
        units[row][col] = nullptr;
    }
}

void Field::setTerrain(int row, int col, TerrainType ttype) {
    terrains[row][col] = Terrain(ttype);
}

void Field::setUnit(int row, int col, Unit* u) {
    units[row][col] = u;
}
#include <string>
#include <cassert>
#include "unit.h"

using namespace std;

// Constructor
Unit::Unit(UnitType t, bool sd, int row, int col)
    : type(t), side(sd), attackType(false), knockoff(false), disarm(false), groundUnit(true), urow(row), ucol(col), moveable(true), attackable(true), hp(0), atk(0)
    {
        switch (type) {
        case SOLDIER:
            hp = 2;
            atk = 1;
            attackType = true;
            knockoff = false;
            disarm = false;
            break;
        case BEE:
            hp = 3;
            atk = 2;
            attackType = true; // melee
            knockoff = false;
            disarm = false;
            groundUnit = false; // air unit
            break;
        case TANK:
            hp = 3;
            atk = 1;
            attackType = false;
            knockoff = true;
            disarm = false;
            break; 
        case Fighter:
            hp = 2;
            atk = 2;
            attackType = true;
            knockoff = false;
            disarm = false;
            groundUnit = false; // air unit
            break;
        case Hydralisk:
            hp = 1;
            atk = 1;
            attackType = true; //melee
            knockoff = true;
            disarm = true;
            break;
        }
    }

// Get the symbol of the unit
string Unit::getSymbol() const
{
    string symbol;
    switch (type) {
    case SOLDIER:
        symbol = side ? "S" : "s";
        break;
    case BEE:
        symbol = side ? "B" : "b";
        break;
    case TANK:
        symbol = side ? "T" : "t";
        break;
    case Fighter:
        symbol = side ? "F" : "f";
        break;
    case Hydralisk:
        symbol = side ? "H" : "h";
        break;
    }
    return symbol+to_string(hp);
}

// Get the coordinate of the current unit
int Unit::getRow() const
{
    return urow;
}

int Unit::getCol() const
{
    return ucol;
}

// Set the coordinates
void Unit::setCoord(int row, int col)
{
    urow = row;
    ucol = col;
}

// unit performs move action
void Unit::move(int row, int col) {
    setCoord(row, col);
}

bool Unit::getSide() const
{
    return side;
}

// Get movement point
int Unit::getMovPoints() const
{
    switch (type) {
    case SOLDIER:
        return 3;
    case TANK:
        return 2;
    case BEE:
        return 4;
    case Fighter:
        return 5;
    case Hydralisk:
        return 3;
    }
    return 0;
}

int Unit::getHP() const
{
    return hp;
}

int Unit::getAtk() const
{
    return atk;
}

void Unit::takeDamage(int dmg)
{
    hp -= dmg;
}

bool Unit::isDead() const
{
    return hp <= 0;
}

bool Unit::isGroundUnit() const
{
    return groundUnit;
}

bool Unit::isAttackable() const
{
    return attackable;
}

bool Unit::isMoveable() const
{
    return moveable;
}

bool Unit::canMove() const
{
    return moveable;
}

bool Unit::canAttack() const
{
    return attackable;
}

bool Unit::isActable() const
{
    return side && (moveable || attackable);
}

void Unit::setMoveable(bool m)
{
    moveable = m;
}

void Unit::setAttackable(bool a)
{
    attackable = a;
}

void Unit::resetActionState()
{
    moveable = true;
    attackable = true;
}

bool Unit::isMelee() const
{
    return attackType;
}

bool Unit::abletoKnockoff() const
{
    return knockoff;
}

bool Unit::abletoDisarm() const
{
    return disarm;
}

UnitType Unit::getType() const {
    return type;
}

void Unit::disarmed() {
    attackable = false;
}
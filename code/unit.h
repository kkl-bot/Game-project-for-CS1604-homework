#ifndef UNITS_H_INCLUDED
#define UNITS_H_INCLUDED

#include <string>

/* Type of Units */
enum UnitType {SOLDIER, TANK, BEE, Fighter, Hydralisk};
/* Class for units */
class Unit {
public:
    Unit(UnitType u, bool sd, int row, int col);

    // UnitType information
    std::string getSymbol() const;

    // Get the coordinate of the current unit
    int getRow() const;
    int getCol() const;

    // Set the coordinates
    void setCoord(int row, int col);

    // unit performs move action
    void move(int row, int col);

    // Check which side the unit belongs to
    bool getSide() const;

    // Get movement point, which depends on unit type
    int getMovPoints() const;

    int getHP() const;
    int getAtk() const;
    void takeDamage(int dmg);
    bool isDead() const;

    bool isGroundUnit() const;

    bool isAttackable() const;

    bool isMoveable() const;

    bool canMove() const;

    bool canAttack() const;

    bool isActable() const;

    void setMoveable(bool m);

    void setAttackable(bool a);

    void resetActionState();

    bool isMelee() const;

    bool abletoKnockoff() const;

    bool abletoDisarm() const;

    UnitType getType() const;

    void disarmed();
    

private:
    UnitType type;
    bool side;
    bool attackType; /*True for melee, False for ranged*/
    bool knockoff; /*True for knockoff, False for normal attack*/
    bool disarm; /*True for disarm, False for normal attack*/
    bool groundUnit;
    int urow, ucol;
    bool moveable = true;
    bool attackable = true;
    int hp;
    int atk;
};

#endif // UNITS_H_INCLUDED

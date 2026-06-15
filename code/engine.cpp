#include <algorithm>
#include <iomanip>
#include <limits>
#include <vector>
#include "engine.h"
#include "terrain.h"
#include "unit.h"
#include "actions.h"
#include "algorithms.h"

using namespace std;


// Forward declaration of auxiliary functions
void printHLine(ostream& os, int n);
string getDpSymbol(dp_mode dp);
Grid<int> getFieldCosts(const Field& field, Unit* u);
Grid<bool> getAttackTargets(const Field& field, Unit* u);
void performKnockoff(Field& field, Unit* target, int atrow, int atcol, int trow, int tcol);
bool performMove(ostream& os, istream& is, Field& field, Unit* u);
bool performAttack(ostream& os, istream& is, Field& field, Unit* u);
bool performAction(Field& field, istream& is, ostream& os, Unit* u, Action act);
bool hasActableUnit(const Field& field);
bool hasFriendlyUnit(const Field& field);
bool hasEnemyUnit(const Field& field);
void resetFriendlyActions(Field& field);
void enemyTurn(Field& field);
void SwampEffect(Field& field);
void RemoveDeadUnits(Field& field);
// load terrains and units into field
void loadMap(std::istream& is, Field& field) {
  //Fill in your code here
  int NT, NU;
  is >> NT >> NU;
  for(int i=0; i<NT; i++){
    int r, c;
    string ttype;
    is >> r >> c >> ttype;
    TerrainType tt;
    if (ttype == "M") tt = MOUNTAIN;
    else if (ttype == "O") tt = OCEAN;
    else if (ttype == "W") tt = SWAMP;
    else tt = PLAIN;
    field.setTerrain(r, c, tt);
  }
    for(int i=0; i<NU; i++){
        int r, c;
        string stype;
        bool side;
        is >> r >> c >> stype;
        UnitType ut;
        if (stype == "S") {
            ut = SOLDIER;
            side = true;
        } else if (stype == "T") {
            ut = TANK;
            side = true;
        } else if (stype == "B") {
            ut = BEE;
            side = false; // bees are enemy units
        } else if (stype == "F") {
            ut = Fighter;
            side = true;
        } else if (stype == "H") {
            ut = Hydralisk;
            side = false;
        } else {
            // default to soldier on our side if unknown
            ut = SOLDIER;
            side = true;
        }
        field.setUnit(r, c, new Unit(ut, side, r, c));
    }
}

Unit* player_select_unit(Field& field, istream& is, ostream& os) {
    while (is) {
        os << "Please select a unit:" << endl;
        int row, col;
        if (!(is >> row >> col))
            return nullptr;

        Unit* u = nullptr;
        SelectUResult selectResult = selectUnit(field, true, row, col, u);
        if (selectResult != SELECTU_SUCCESS) {
            if (selectResult == SELECTU_NO_UNIT) {
                os << "No unit at (" << row << ", " << col << ")!" << endl;
            } else if (selectResult == SELECTU_WRONG_SIDE) {
                os << "Unit at (" << row << ", " << col << ") is an enemy!" << endl;
            }
            continue;
        }
        return u;
    }
    return nullptr;
}

int player_select_action(Field& field, istream& is, ostream& os, Unit* u) {
    (void)field;
    vector<Action> acts = getActions(u);
    
    for (size_t i = 0; i < acts.size(); i++) {
        os << (i + 1) << ".";
        if (acts[i] == MOVE)
            os << "Move ";
        else if (acts[i] == ATTACK)
            os << "Attack ";
        else if (acts[i] == SKIP)
            os << "Skip ";
    }
    os << endl;
    while (is) {
        os << "Select your action:" << endl;
        int actionIdx;
        if (!(is >> actionIdx))
            return -1;

        if (actionIdx < 1 || actionIdx > (int)acts.size()) {
            os << "Invalid action!" << endl;
            continue;
        }

        return actionIdx - 1;
    }
    return -1;
}

// Main loop for playing the game
void play(Field& field, istream& is, ostream& os)
{
    while (is) {
        
        displayField(os, field, Grid<bool>(), DP_DEFAULT, false);
        if (!hasEnemyUnit(field)) {
            os << "Won" << endl;
            return;
        }
        if (!hasFriendlyUnit(field)) {
            os << "Failed" << endl;
            return;
        }
        
        if(is.eof()){
            return;
        }

        while (true) {
            if (!hasActableUnit(field)) {
                os << "No more actable units." << endl;
                break;
            }
            displayField(os, field);
            os << "End this turn (y,n)?" << endl;
            string answer;
            if (!(is >> answer))
                return;
            if (answer == "y")
                break;
            if (answer != "n")
                continue;

            Unit* u = nullptr;
            while (is) {
                u = player_select_unit(field, is, os);
                if (u == nullptr)
                    return;
                if (!u->isActable()) {
                    os << "Unit at (" << u->getRow() << ", " << u->getCol() << ") is not actable!" << endl;
                    continue;
                }
                break;
            }
            if (u == nullptr)
                return;

            int actionIdx = player_select_action(field, is, os, u);
            if (actionIdx < 0)
                return;

            vector<Action> acts = getActions(u);
            Action act = acts[actionIdx];

            if (!performAction(field, is, os, u, act))
                return;

            if (act == MOVE)
                u->setMoveable(false);
            else if (act == ATTACK)
                u->setAttackable(false);
        }

        resetFriendlyActions(field);
        enemyTurn(field);
        SwampEffect(field);
        RemoveDeadUnits(field);
                
            
        
    }
}

// Display the field on the out stream os
void displayField(ostream& os, const Field& field, const Grid<bool>& grd, dp_mode dp, bool showActable)
{
    int height = field.getHeight();
    int width = field.getWidth();
    string dp_symbol = getDpSymbol(dp);

    os << endl;
    // Print the x coordinates
    os << "  ";
    for (int i = 0; i < width; i++)
        os << setw(3) << i << " ";
    os << endl;

    printHLine(os, width);
    for (int i = 0; i < height; i++) {
        os << setw(2) << i;
        for (int j = 0; j < width; j++) {
            os << '|';
            const Unit* u = field.getUnit(i,j);
            Terrain t = field.getTerrain(i, j);
            string sym;
            int colWidth = 3;
            bool show_plus = (showActable && dp == DP_DEFAULT && u != nullptr && u->getSide() && u->isActable());
            if (grd.inBounds(i,j) && grd[i][j]) {
                os << setw(1) << dp_symbol;
                colWidth -= 1;
            }

            if (u != nullptr) {
                sym = u->getSymbol();
                if (show_plus)
                    sym = "+" + sym;
            } else {
                sym = t.getSymbol();
            }
            os << setw(colWidth) << sym;
        }
        os << '|' << endl;
        printHLine(os, width);
    }
    os << endl;
}

bool hasActableUnit(const Field& field)
{
    for (int i = 0; i < (int)field.getHeight(); i++) {
        for (int j = 0; j < (int)field.getWidth(); j++) {
            Unit* u = field.getUnit(i, j);
            if (u != nullptr && u->getSide() && u->isActable())
                return true;
        }
    }
    return false;
}

bool hasFriendlyUnit(const Field& field)
{
    for (int i = 0; i < (int)field.getHeight(); i++) {
        for (int j = 0; j < (int)field.getWidth(); j++) {
            Unit* u = field.getUnit(i, j);
            if (u != nullptr && u->getSide())
                return true;
        }
    }
    return false;
}

bool hasEnemyUnit(const Field& field)
{
    for (int i = 0; i < (int)field.getHeight(); i++) {
        for (int j = 0; j < (int)field.getWidth(); j++) {
            Unit* u = field.getUnit(i, j);
            if (u != nullptr && !u->getSide())
                return true;
        }
    }
    return false;
}

void resetFriendlyActions(Field& field)
{
    for (int i = 0; i < (int)field.getHeight(); i++) {
        for (int j = 0; j < (int)field.getWidth(); j++) {
            Unit* u = field.getUnit(i, j);
            if (u != nullptr && u->getSide())
                u->resetActionState();
        }
    }
}

// Print the horizontal line
void printHLine(ostream& os, int n)
{
    os << "  ";
    for (int i = 0; i < n; i++)
        os << "+---";
    os << "+" << endl;
}

// symbol used in displayField
string getDpSymbol(dp_mode dp) {
    switch (dp) {
    case DP_MOVE:
        return ".";
    case DP_ATTACK:
        return "*";
    case DP_DEFAULT:
    default:
        return " ";
    }
}

bool performAction(Field& field, istream& is, ostream& os, Unit* u, Action act) {
    switch(act) {
    case MOVE:
        return performMove(os, is, field, u);

    case ATTACK:
        return performAttack(os, is, field, u);

    case SKIP:
        return true;

    default:
        os << "(Action not implemented yet)" << endl;
        return false;
    }
}

static pair<int,int> getBestEnemyMoveTarget(const Field& field, Unit* u, const Grid<bool>& reachable)
{
    vector<pair<int,int>> friendlies;
    for (int i = 0; i < (int)field.getHeight(); i++) {
        for (int j = 0; j < (int)field.getWidth(); j++) {
            Unit* unit = field.getUnit(i, j);
            if (unit != nullptr && unit->getSide())
                friendlies.emplace_back(i, j);
        }
    }

    pair<int,int> best = make_pair(u->getRow(), u->getCol());
    int bestDist = numeric_limits<int>::max();
    for (int i = 0; i < (int)field.getHeight(); i++) {
        for (int j = 0; j < (int)field.getWidth(); j++) {
            if (!reachable.inBounds(i, j) || !reachable[i][j])
                continue;
            if (!(i == u->getRow() && j == u->getCol()) && field.getUnit(i, j) != nullptr)
                continue;

            int nearest = numeric_limits<int>::max();
            for (auto& f : friendlies) {
                int dist = abs(i - f.first) + abs(j - f.second);
                if (dist < nearest)
                    nearest = dist;
            }
            if (nearest < bestDist || (nearest == bestDist && make_pair(i, j) < best)) {
                bestDist = nearest;
                best = make_pair(i, j);
            }
        }
    }
    return best;
}

static pair<int,int> getEnemyAttackTarget(const Field& field, Unit* u)
{
    Grid<bool> targets = getAttackTargets(field, u);
    pair<int,int> best = make_pair(numeric_limits<int>::max(), numeric_limits<int>::max());
    bool found = false;
    for (int i = 0; i < (int)field.getHeight(); i++) {
        for (int j = 0; j < (int)field.getWidth(); j++) {
            if (!targets.inBounds(i, j) || !targets[i][j])
                continue;
            Unit* target = field.getUnit(i, j);
            if (target == nullptr || !target->getSide())
                continue;
            if (!found || make_pair(i, j) < best) {
                best = make_pair(i, j);
                found = true;
            }
        }
    }
    return best;
}

static void enemyMove(Field& field, Unit* u)
{
    Grid<int> costs = getFieldCosts(field, u);
    Grid<bool> reachable = searchReachable(costs, u->getRow(), u->getCol(), u->getMovPoints());
    pair<int,int> dest = getBestEnemyMoveTarget(field, u, reachable);
    if (dest.first == u->getRow() && dest.second == u->getCol())
        return;
    field.moveUnit(u->getRow(), u->getCol(), dest.first, dest.second);
}

static void enemyAttack(Field& field, Unit* u)
{
    pair<int,int> targetPos = getEnemyAttackTarget(field, u);
    if (targetPos.first == numeric_limits<int>::max())
        return;

    int atrow = u->getRow();
    int atcol = u->getCol();
    int trow = targetPos.first;
    int tcol = targetPos.second;
    Unit* target = field.getUnit(trow, tcol);
    if (target == nullptr || !target->getSide())
        return;

    bool isTank = u->getType() == TANK;
    Terrain targetTerrain = field.getTerrain(trow, tcol);
    bool isAttackingMountain = (targetTerrain.getSymbol() == "/\\");
    if (isAttackingMountain && !isTank)
        return;

    target->takeDamage(u->getAtk());
    if (u->abletoKnockoff()) {
        performKnockoff(field, target, atrow, atcol, trow, tcol);
    }
    if (isAttackingMountain && isTank) {
        field.setTerrain(trow, tcol, PLAIN);
    }
    for (int i = 0; i < (int)field.getHeight(); i++) {
        for (int j = 0; j < (int)field.getWidth(); j++) {
            Unit* deadUnit = field.getUnit(i, j);
            if (deadUnit != nullptr && deadUnit->isDead())
                field.removeUnit(i, j);
        }
    }
    if (u->abletoDisarm()) {
        target->setAttackable(false);
    }
}

static vector<Unit*> getEnemyUnits(Field& field)
{
    vector<Unit*> enemies;
    for (int i = 0; i < (int)field.getHeight(); i++) {
        for (int j = 0; j < (int)field.getWidth(); j++) {
            Unit* u = field.getUnit(i, j);
            if (u != nullptr && !u->getSide())
                enemies.push_back(u);
        }
    }
    sort(enemies.begin(), enemies.end(), [](Unit* a, Unit* b) {
        if (a->getRow() != b->getRow())
            return a->getRow() > b->getRow();
        return a->getCol() > b->getCol();
    });
    return enemies;
}

void enemyTurn(Field& field)
{
    vector<Unit*> enemies = getEnemyUnits(field);
    for (Unit* e : enemies) {
        if (!hasFriendlyUnit(field))
            break;
        if (field.getUnit(e->getRow(), e->getCol()) != e)
            continue;
        enemyMove(field, e);
        if (!hasFriendlyUnit(field))
            break;
        enemyAttack(field, e);
    }
}

void SwampEffect(Field& field)
{
    int height = field.getHeight();
    int width = field.getWidth();

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            Terrain terrain = field.getTerrain(i, j);
            if (terrain.getSymbol() != "\\/")
                continue;

            for (int dr = -2; dr <= 2; dr++) {
                for (int dc = -2; dc <= 2; dc++) {
                    int nr = i + dr;
                    int nc = j + dc;
                    if (nr < 0 || nc < 0 || nr >= height || nc >= width)
                        continue;
                    Unit* u = field.getUnit(nr, nc);
                    if (u != nullptr) {
                        u->takeDamage(1);
                    }
                }
            }
        }
    }
}

// Perform the move action
bool performMove(ostream& os, istream& is, Field& field, Unit* u)
{
    int srow = u->getRow();
    int scol = u->getCol();
    Grid<int> costs = getFieldCosts(field, u);
    Grid<bool> grd = searchReachable(costs, srow, scol, u->getMovPoints());

    displayField(os, field, grd, DP_MOVE);

    while (true) {
        os << "Please enter your destination:" << endl;

        int trow, tcol;
        if (!(is >> trow >> tcol))
            return false;

        if (!grd.inBounds(trow, tcol) || !grd[trow][tcol]) {
            os << "Not a valid destination" << endl;
            continue;
        }

        if (!field.moveUnit(srow, scol, trow, tcol)) {
            os << "Not a valid destination" << endl;
            continue;
        }

        return true;
    }
}

// Find attack targets for a unit based on its range and enemy positions
Grid<bool> getAttackTargets(const Field& field, Unit* u)
{
    int h = field.getHeight();
    int w = field.getWidth();
    Grid<bool> targets(h, w);
    int srow = u->getRow();
    int scol = u->getCol();
    bool isMelee = u->isMelee();

    // initialize
    for (int i = 0; i < h; i++)
        for (int j = 0; j < w; j++)
            targets[i][j] = false;
    
    if(u->getType() == Fighter){
        const int dr[4] = {-1, 1, 0, 0};
        const int dc[4] = {0, 0, -1, 1};
        for (int k = 0; k < 4; k++) {
            int nr = srow + dr[k]*2;
            int nc = scol + dc[k]*2;
            if (!targets.inBounds(nr, nc)) continue;
            targets[nr][nc] = true;
        }
    } else if (isMelee) {
        // Mark all adjacent squares (potential melee targets) regardless of unit presence
        const int dr[4] = {-1, 1, 0, 0};
        const int dc[4] = {0, 0, -1, 1};
        for (int k = 0; k < 4; k++) {
            int nr = srow + dr[k];
            int nc = scol + dc[k];
            if (!targets.inBounds(nr, nc)) continue;
            targets[nr][nc] = true;
        }
    } else {
        // Ranged: mark every square along four directions until out of bounds.
        // Include plains and stop only after marking the first non-plain or unit
        const int dr[4] = {-1, 1, 0, 0};
        const int dc[4] = {0, 0, -1, 1};
        for (int k = 0; k < 4; k++) {
            int nr = srow;
            int nc = scol;
            while (true) {
                nr += dr[k];
                nc += dc[k];
                if (!targets.inBounds(nr, nc)) break;
                targets[nr][nc] = true; // mark reachability regardless of unit

                Terrain terrain = field.getTerrain(nr, nc);
                Unit* target = field.getUnit(nr, nc);
                bool isPlain = terrain.getSymbol() == "  ";

                if (target != nullptr) {
                    // encountered a unit: mark and stop
                    break;
                }
                if (!isPlain) {
                    // encountered non-plain (mountain/ocean): mark; stop regardless of unit type
                    break;
                }
                // plain cell: continue scanning
            }
        }
    }

    return targets;
}

bool performAttack(ostream& os, istream& is, Field& field, Unit* u)
{
    int atrow = u->getRow();
    int atcol = u->getCol();
    Grid<bool> targets = getAttackTargets(field, u);
    displayField(os, field, targets, DP_ATTACK);

    while (true) {
        os << "Please enter your target:" << endl;

        int trow, tcol;
        if (!(is >> trow >> tcol))
            return false;

        if (!targets.inBounds(trow, tcol) || !targets[trow][tcol]) {
            os << "Not a valid target" << endl;
            continue;
        }
        //cerr << "DEBUG target coords=" << trow << "," << tcol << " inBounds=" << targets.inBounds(trow,tcol) << " targetFlag=" << targets[trow][tcol] << "\n";
        Unit* target = field.getUnit(trow, tcol);
        Terrain targetTerrain = field.getTerrain(trow, tcol);
        bool isAttackingMountain = (targetTerrain.getSymbol() == "/\\");
        bool isTank = u->getType() == TANK;
        
        // If attacking mountain, only tank can affect it
        if (isAttackingMountain && !isTank) {
            os << "Not a valid target" << endl;
            continue;
        }
        // Allow attacking empty terrain: non-tank attacks on empty terrain have no effect
        // (so we proceed even if target == nullptr)

        // Execute damage first (only if there's a unit)
        if (target != nullptr) {
            if ((target->getSide() == u->getSide()) && (u->getType() == Fighter)) {
                target->takeDamage(-(u->getAtk()));
            } else {
                target->takeDamage(u->getAtk());
            }
            // Execute knockoff effect if applicable (only on units, not terrain)
            if (u->abletoKnockoff()) {
                performKnockoff(field, target, atrow, atcol, trow, tcol);
            }
            
            if (u->abletoDisarm()) {
                target->setAttackable(false);
            }
        }
        
        // Fighter's attack has an additional knockoff effect on adjacent units around the target, regardless of whether the target is a unit or terrain
        if (u->getType() == Fighter) {
            int tr = trow;
            int tc = tcol;
            const int dr[4] = {-1, 1, 0, 0};
            const int dc[4] = {0, 0, -1, 1};
            for (int k = 0; k < 4; k++) {
                int nr = tr + dr[k];
                int nc = tc + dc[k];
                if (nr < 0 || nc < 0 || nr >= (int)field.getHeight() || nc >= (int)field.getWidth()) {
                    //cerr << "skip adjacent check out of bounds: " << nr << "," << nc << "\n";
                    continue;
                }
                if (field.getUnit(nr, nc) != nullptr) {
                    //cerr << "fighter adjacent unit at " << nr << "," << nc << "\n";
                    performKnockoff(field, field.getUnit(nr, nc), tr, tc, nr, nc);
                }
            }
        }
        
        // Tank destroys mountain terrain
        if (isAttackingMountain && (u->getType() == TANK)) {
            field.setTerrain(trow, tcol, PLAIN);
        }
        
        // Remove dead units after all effects complete
        RemoveDeadUnits(field);

        return true;
    }
}

// Perform knockoff effect for a unit based on attack direction and terrain
void performKnockoff(Field& field, Unit* target, int atrow, int atcol, int trow, int tcol)
{
    // Calculate knockoff direction (from attacker toward target)
    int dr = 0, dc = 0;
    if (trow < atrow) dr = -1;
    else if (trow > atrow) dr = 1;
    if (tcol < atcol) dc = -1;
    else if (tcol > atcol) dc = 1;
    
    // Determine knockoff destination
    int newrow = trow + dr;
    int newcol = tcol + dc;
    
    // Check boundary (unit stays put if out of bounds)
    if (newrow < 0 || newcol < 0 || (size_t)newrow >= field.getHeight() || (size_t)newcol >= field.getWidth()) {
        return;
    }
    
    Unit* obstacle = field.getUnit(newrow, newcol);
    if (obstacle != nullptr) {
        // Obstacle unit: both take 1 damage, target stays put
        target->takeDamage(1);
        obstacle->takeDamage(1);
        return;
    }
    
    Terrain terrain = field.getTerrain(newrow, newcol);
    string terrainSym = terrain.getSymbol();
    
    if (terrainSym == "  ") {
        // Plain: unit enters
        field.moveUnit(trow, tcol, newrow, newcol);
    } else if (terrainSym == "/\\") {
        // Mountain: unit takes 1 damage, turn to plain
        target->takeDamage(1);
        field.setTerrain(newrow, newcol, PLAIN);
    } else if (terrainSym == "~~") {
        // Ocean: ground unit hp becomes 0, air unit enters
        if (target->isGroundUnit()) {
            target->takeDamage(target->getHP());
        } else {
            field.moveUnit(trow, tcol, newrow, newcol);
        }
    } else if (terrainSym == "\\/") {
        if (target->isGroundUnit()) {
            field.moveUnit(trow, tcol, newrow, newcol);
        } else {
            //stay put if air unit is knocked into swamp
            return;
        }
    }
}

// Convert field to costs
// The cost should depend on the terrain type and unit type
Grid<int> getFieldCosts(const Field& field, Unit* u){
    int h = field.getHeight();
    int w = field.getWidth();
    Grid<int> costs(h, w);
    string symbol = u->getSymbol();
    const int unreachable = 100; // a large number representing unreachable cells

    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {
            if (i == u->getRow() && j == u->getCol()) {
                costs[i][j] = 0;
                continue;
            }

            if (field.getUnit(i, j) != nullptr) {
                costs[i][j] = unreachable;
                continue;
            }

            string terrainSymbol = field.getTerrain(i, j).getSymbol();

            //ground units cannot enter ocean and mountains; air units cannot enter mountains and swamp
            bool isGround = u->isGroundUnit();
            if (terrainSymbol == "  ") {
                costs[i][j] = 1;
            } else if (terrainSymbol == "/\\") {
                costs[i][j] = unreachable;
            } else if (terrainSymbol == "~~") {
                costs[i][j] = isGround ? unreachable : 1;
            } else if (terrainSymbol == "\\/") {
                costs[i][j] = isGround ? 1 : unreachable;
            } else {
                costs[i][j] = 1;
            }
        }
    }

    return costs;
}

void RemoveDeadUnits(Field& field) {
    int height = field.getHeight();
    int width = field.getWidth();
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            Unit* deadUnit = field.getUnit(i, j);
            if (deadUnit != nullptr && deadUnit->isDead()) {
                field.removeUnit(i, j);
            }
        }
    }
}
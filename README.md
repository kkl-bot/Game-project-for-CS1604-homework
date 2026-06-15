# Tactical Grid Combat: Player Rules & Command Guide

This guide details the core rules, unit behaviors, terrain mechanics, and step-by-step command inputs required to play the turn-based tactical grid combat game.

---

## Section 1: Core Game Rules

The game is played on an **8 × 8 Grid Battlefield**. 

* **Victory Condition:** Eliminate all enemy alien units (**Vek**) on the board.
* **Failure Condition:** All player-controlled human units are eliminated while enemies remain.
* **Turn Sequence:** The game alternatives between the **Player Phase** and the **Enemy Phase**. During the Player Phase, you can command each friendly unit to perform actions. Once your actions are finished, the enemy units execute their actions using a deterministic AI.

### 1.1 Units Reference

| Symbol | Faction | Type | Attack Property | Max HP | ATK | Move Range |
| :---: | :---: | :---: | :--- | :---: | :---: | :---: |
| **S** | Player | Ground | Melee Damage | 2 | 1 | 3 |
| **T** | Player | Ground | Ranged Damage + Knockback | 3 | 1 | 2 |
| **F** | Player | Air | Strategic Support / Flying | 2 | 2 | 5 |
| **B** | Enemy | Air | Melee Damage / Flying | 3 | 2 | 4 |
| **H** | Enemy | Ground | Melee Damage + Knockback + Disarm | 1 | 1 | 3 |

* **Display Notation:** Units on the battlefield are rendered with their type symbol and current HP (e.g., `S2` means a Soldier with 2 HP). Player units with remaining actions are prefixed with a `+` sign (e.g., `+T3`). Enemy units are displayed in lowercase (e.g., `b3` or `h1`).

### 1.2 Terrain & Movement Cost

Different units consume different amounts of Movement Points based on their position type (Ground vs. Air):

| Symbol | Terrain | Ground Move Cost | Air Move Cost | Special Collision / Displacement Effects |
| :---: | :---: | :---: | :---: | :--- |
| `  ` | Plains | 1 | 1 | Standard transit tile. |
| `/\` | Mountain | 100 (Impassable) | 100 (Impassable) | **Colliding:** Unit takes 1 damage, stops moving, and the mountain breaks into Plains. |
| `~~` | Ocean | 100 (Impassable) | 1 | **Falling in:** Any ground unit entered/forced here instantly dies (`HP = 0`). |
| `/ ` | Swamp | 1 | 100 (Impassable) | **Decay Field:** Triggers a 5x5 area AOE at the end of Enemy turn; all inside lose 1 HP. |
| N/A | Enemy/Ally| 100 (Impassable) | 100 (Impassable) | **Colliding:** Both units take 1 damage and their movement terminates. |
| N/A | Map Edge | Impassable | Impassable | Halts physical displacements safely. |

### 1.3 Combat & Status Mechanics
* **Knockback:** Certain attacks push the target 1 tile backward away from the attacker. If the pushed unit hits a Mountain, another unit, or the Map Edge, it takes 1 collision damage.
* **Disarm Status:** Applied by the enemy Hydralisk (`H`). Disarmed units cannot use attack commands on their next turn.
* **Tank Specialty:** A direct attack from a Tank (`T`) instantly transforms a Mountain tile into a Plains tile.
* **Fighter Jet Mechanics (`F`):** * Attacks targets exactly 2 tiles away orthogonally (skipping the immediate neighbor).
  * If the target is an ally, it **heals** them by its ATK value (up to Max HP) instead of damaging them.
  * Triggers an expansion blast that knocks back all 4 orthogonal tiles adjacent to the targeted tile.

---

## Section 2: Command Input Guide (How to Play)

The game interaction is completely driven via text commands in the terminal interface. Follow the console prompt cycle below to execute your turn:

### Step 1: Selecting a Unit
At the start of your turn, the game will prompt you to select a coordinate:
```text
Please select a unit:

```

* **How to respond:** Enter the Row and Column indices separated by a space (e.g., `2 3` to select the unit at Row 2, Column 3).
* **Errors:** * If the cell is empty: `No unit at (R, C)!`
* If you select an enemy: `Unit at (R, C) is an enemy!`
* If the unit has already acted this turn: `Unit at (R, C) is not actable!`



### Step 2: Choosing an Action

Once a valid unit is selected, you will be presented with an action list:

```text
1.Move 2.Attack 3.Skip
Select your action:

```

* **How to respond:** Type `1`, `2`, or `3` depending on your strategy.
* **Errors:** Entering any other value will trigger: `Invalid action!`

#### Option 1: Executing a Move Command

If you select `1.Move`, the map will refresh, highlighting all reachable tiles with a dot (`.`).

```text
Please enter your destination:

```

* **How to respond:** Input the target coordinates (e.g., `2 5`).
* **Errors:** If you choose a tile beyond the unit's range or an impassable tile, the system alerts: `Not a valid destination`

#### Option 2: Executing an Attack Command

If you select `2.Attack`, the map highlights valid target zones with an asterisk (`*`).

```text
Please enter your target:

```

* **How to respond:** Input the coordinate of the tile you wish to attack (e.g., `3 5`).
* **Errors:** If the targeted tile is outside the attack range criteria: `Not a valid target`

#### Option 3: Skipping Actions

If you select `3.Skip`, the chosen unit forfeits its remaining movement/attack capabilities for the current turn cycle.

### Step 3: Concluding Your Phase

When you have finished commanding your units, or if you wish to pass the turn early, the console will query:

```text
End this turn (y,n)?

```

* **How to respond:** Type `y` to hand over control to the enemy AI, or `n` to continue commanding available units.
* **Auto-Pass:** If all your units run out of actions, the phase terminates automatically, printing: `No more actable units.`


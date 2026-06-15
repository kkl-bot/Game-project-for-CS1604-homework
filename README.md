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
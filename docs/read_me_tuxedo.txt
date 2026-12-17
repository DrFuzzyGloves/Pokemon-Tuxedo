How to use:

The letter code corresponds to comments left inside Pokemon-Tuxedo.
Search "XXXX" (four letters) to jump all markers for a system.
Search "XXXX1" (letter + subset number) to narrow to one piece.

G–Z are taken. New categories add a leading G and reuse G–Z:
  next = GG (search GGGGG), then GH (GHHHH), GI (GIIII), …

This tree is Crossroads (Hoenn + Kanto + Sevii) plus Tuxedo systems.
Johto is out of scope. Stock maps stay; Birch Lab 2F is the only custom map.

Legend:
G   Experience modifier
G1  Additive bonus pool (Smooth/Steep)
G2  Dynamic scaled formula (Smooth/Steep)
G3  Blunting factor
G4  Floor and 3x ceiling
G5  XP Rate: Smooth / Steep / Classic / Flat
G6  Classic = stock scaled; Flat = stock raw before level scale
G7  XP Cap vs next gym/champion ace (+3..-2 by setting; Classic off)

H   Level Scaling
H1  Player's average level (anti-cheese floor vs highest)
H2  Shift the enemy toward that average (trainer band)
H3  Experience matches the new level
H4  Stats match the new level
H5  Wild level band
H6  Wild evolution
H7  Boss level band
H8  Boss evolution
H9  Regular trainer evolution
H10 A solo way to evolve
H11 Evolution items on wild Pokemon
H12 Regional form from a held item
H13 Separate lower/upper bound % (trainer asymmetric; wild/boss split-ready)

I   Old experience factor
I1  Divide by 7 for Smooth/Steep; Classic/Flat use stock path

J   Difficulty / Options tree
J1  New game writes the starting difficulty
J2  Difficulty menu preload
J3  Open the difficulty menu
J4  Difficulty menu text
J5  Difficulty menu drawing
J6  Difficulty menu input
J7  Saved difficulty and the lock flag
J8  Hall of Fame unlocks the menu
J9  Locked clear mark on the trainer card
J10 Nested Options: Game speed / Controls / Sound / Frame / Gameplay
J11 B backs up a level; root Exit leaves settings; locked Gameplay shows (LOCKED)
J12 Option description panel on leaf menus (bottom 3 rows; placeholder <NAME> at <LEVEL>)
J13 Mute ON/OFF in Sound; optionsMute gates BGM/SE via ApplyOptionsMute
J14 Gameplay Gimmicks submenu (Z / Mega / D-G Max / Tera); default off; CanActivate gate
J15 Header L EXIT (SELECT EXIT while L=A); Exit row only on root Options
J16 In-battle summary: hold L/R on skills page for IVs/EVs; header L/R

K   Boss battles
K1  How many bosses and how big a draft can be stored
K2  Saved static roster
K3  One Pokemon's packed data
K4  Gym draft versus rival draft, and the roster ids
K5  Packing macro
K6  Move library
K7  EV spread
K8  IVs
K9  Nature and ability
K10 Moves for the level band
K11 Seeded roll
K12 Draft, including the rival's fixed starter ace
K13 Which trainer uses which pool
K14 Counterpick
K15 Build the party
K16 Trim the player's party to the chosen size
K17 Where a trainer battle asks for a boss party
K18 Single or double choice
K19 Shared pre-battle script
K20 A loss with a trimmed party still counts as a loss
K21 Boss level band
K22 Boss evolution
K23 Roxanne
K24 Brawly
K25 Wattson
K26 Flannery
K27 Norman
K28 Winona
K29 Tate and Liza
K30 Juan
K31 Sidney
K32 Phoebe
K33 Glacia
K34 Drake
K35 Wallace
K36 Brendan and May
K37 Wally
K38 Archie
K39 Maxie
K40 Matt
K41 Shelly
K42 Tabitha
K43 Steven
K44 Brock
K45 Misty
K46 Lt. Surge
K47 Erika
K48 Koga
K49 Sabrina
K50 Blaine
K51 Giovanni
K52 Lorelei
K53 Bruno
K54 Agatha
K55 Lance
K56 Rival Blue
K57 Champion Blue

L   Legendary battles outside the hunt
L1  Filter
L2  Scripted/fixed levels (no HHHH wild band)

M   Intro (Crossroads dual-start; no school map)
M1  New Game region picker (Kanto / Hoenn) then Oak or Birch
M2  Naming screen
M3  Region intro scripts (stock); Kanto skips controls/Pikachu tutorials → Oak
M4  Post-name settings survey (nuzlocke, difficulty, gen, wild, weights, stats; Dive In hint)

N   Start conditions
N1  Shop prices (diffShop % + player-level catalog)
N2  Running shoes / PokéNav defaults as needed
N3  Options defaults on new game (incl. B-to-walk default)

O   Wild Tables
O1  Which table a wild battle uses
O2  Tier roll
O3  Habitat roster and tickets
O4  Empty tier walk
O5  Zone level and scaling handoff
O6  Zone type filter
O7  Home-region ticket weight
O8  Expanded rebuild: Hoenn + Kanto + Sevii only; remap by map NAME
O9  Expanded runtime form roll

P   Region selection
P1  SaveBlock2 playerRegion (Crossroads)
P2  PC travel Oldale <-> Viridian

Q   HM field use
Q1  Using the move in the overworld
Q2  A party member can use it

R   R.E.S.E.T.
R1  Locked box flag
R2  Lock and unlock boxed Pokemon
R3  Locked Pokemon fade gate (Nuzlocke_MonIsLocked)
R4  Party carryover order labels
R5  Lab terminal (Birch Lab 2F)
R6  Room check before a reset
R7  Bag and PC items are archived
R8  Difficulty is set aside and put back
R9  Choose which party members carry over
R10 Story flags reset, the rest of the save stays
R11 Expert sweep, nothing carries over
R12 A story reset also clears the legend hunt

S   Wild tables
S1  Water, rock, and fishing slots raised to 12
S2  Wild Pokemon are the first form in the line

T   Legend hunt
T1  Save record
T2  Roster from wild family tiers 5-7
T3  Water zones and land zones
T4  Pressure from walking
T5  Roll and tier gates
T6  Catching one and the rating it adds
T7  It shows up in the wild battle
T8  It runs, and balls fail on other legendaries
T9  Evolution follows the open dex entry (UI on Birch Lab 2F)
T10 A story reset clears the hunt
T11 Beating a story legendary unlocks it

U   Player Level
U1  Mode Classic / Fast / Normal / Complete (Options > Experience)
U2  Level and XP in SaveBlock2
U3  Effective level for unlocks
U4  Trainer card display
U5  Catch boost
U6  Friend boost
U7  Mart Buy opens the buy-menu catalog (not the old field list)
U8  Category / subcategory pages with money, descriptions, SELECT exit
U9  Skills / XP dialog (price overrides are U8 / N1)
U10 Classic mart list when Player Level is Classic (off)
U11 TM01–TM100 teach list forks when Player Level is ON (classic FOREACH_TM when off)
U12 Shop list shows move name; description is "TMXX: " + move text (auto-wrap)

V   Enemy Rosters
V1  Save field (Classic / Seeded / Dynamic / Random)
V2  Seeded uses trainer id; Dynamic/Random use Random()
V3  Species-only swap by type+tier; bosses stay on KKKK
V4  Hook after NPC party create; Options Encounters menu
V5  Home-region ticket weight on Seeded/Dynamic (not Random)

W   Battle Speed pacing (CLASSIC / FAST)
W1  ExtraFrame only for early intro slides (BG/party); cut before first mon send
W2  FAST halves waitmessage/pause (~B_WAIT_TIME / 2; reintroduced after HP fix)
W5  FAST = B_FAST_HP_DRAIN / B_FAST_EXP_GROW (reintroduced after HP snap fix)
W6  FAST player mon slide-in uses bigger steps (not ExtraFrame)
W7  Keep healthboxes visible during move anims under FAST

X   Gameplay Data
X1  physSpecSplit (SaveBlock3)
X2  gen1To cap (SaveBlock3)
X3  Options > Gameplay > Data page
X4  GetBattleMoveCategory when split OFF
X5  Wild/TM/learnset gen filter

Y   Nuzlocke
Y1  SaveBlock3 NuzlockeSave
Y2  Catch key (map / MAPSEC / badge)
Y3  Mark on ball throw (not encounter sight)
Y4  Dupe / static / shiny / grace / nick / wipe
Y5  Desk reset warps to Birch Lab 2F

Z   Crossroads kept hooks
Z1  Dual-start title / main_menu
Z2  playerRegion + rivalName in SaveBlock2
Z3  FLAG_CROSSOVER_IS_FRLG
Z4  Oldale/Viridian PC travel
Z5  FRLG map _Frlg folders / MAP_ ids

GG  Show Types (battle type icons)
GG1 Type icons beside HP bars (under cream healthbox card)
GG2 Seen/caught gates (B_SHOW_TYPES)
GG3 Send-out / switch-in: replace leftover icons at this position

Notes:
- Search uses the four-letter form in comments (HHHH, XXXX, YYYY, ZZZZ).
- After Z, search the five-letter form (GGGGG, GHHHH, …).
- H7/H8 and K21/K22 tag the same boss band and evolution paths from both systems.
- H13 trainer lower 12/11/10/9/8/8 and upper 8/8/9/10/11/12 (Rookie→Expert).
- O2 tier cutoffs in code: 0-450 T1, 451-800 T2, 801-975 T3, 976-1023 T4 (roll 0-1023).
- P and Z overlap on purpose: P1/P2 tag the Tuxedo region/PC travel sites; Z2/Z4 tag the same Crossroads hooks kept from the donor.
- V defaults to Classic.
- W Options FAST = snappy intro slides + fast HP/EXP bars + halved script waits.
- Git tags: tuxedo-baseline, tuxedo-p0-options-data … tuxedo-p8-lab-reset-hunt.
- Donor systems: pokeemerald-expansion (local). Maps: stock Crossroads.

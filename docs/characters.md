# The characters

Every wrestler, manager and valet the game can put in the ring is a character, known by a character id. This page
explains the id, where the game keeps each character's data and names, and lists all 88 characters.

## The character id

A character id is written `0xBNN`: bank `B` (0 to 9), then the character's place in that bank, counted from 1. Sting is
`0x001`, the first of bank 0; Hollywood Hogan is `0x201`, the first of bank 2. The banks hold 12, 15, 13, 10, 4, 8, 6,
6, 8 and 6 characters: 88 in all. Managers are bank 8 and valets bank 9; the other banks mix wrestlers from every
group.

The game reads a character's data from tables indexed by the id:

- `D_80038A64`, the character table: for each bank, a list of resource ids, one per character. It names the first of
  three resources that follow one another: the 64-byte profile, the move table (279 entries) and the animation list.
  `loadPlayerResourceSet` loads the three for each player before a match. Several characters can share one set: 13
  characters use Sting's (`0x1F7`).
- `D_80031998` (body type and height), `D_80032B44` (costume lists), `D_80036710` (the look and colours of each of
  the four variants) and `D_80031060` (the sounds). The look and the costume come from these, not from the profile, so
  a character keeps its own look whatever profile it loads.

## Names

The names are in `lookupSubTables` (`D_8003A4F8`): 13 tables of name entries. Tables 0 to 8 are the select screen's
nine pages (at most nine wrestlers each), table 9 the managers and table 10 the valets; tables 11 and 12 are the
Cruiserweight cup's pages and reuse the same entries. A name entry holds the character id, the name, height and weight
texts, the entrance and a manager.

`buildWrestlerNameRecord` looks for the id in tables 0 to 10. A character in none of them gets the blank entry
`D_8003A59C`, so it has no name: 12 characters are like that (see the list).

A name holds marks that give two names from one text. The long name is the text without `<`, `>` and anything between
`{` and `}` (`func_80028C44`); the short name is only what is between `<` and `>` or `{` and `}` (`func_80028BB8`).
`<R>ick{.}< Steiner>` gives "Rick Steiner" and "R. Steiner"; `Diamond Dallas Page{DDP}` gives "Diamond Dallas Page"
and "DDP". Two characters change name with their variant: Kanyon (`0x404`) is "Mortis" and AKI man (`0x601`) is
"THQ man" in variants 1 and 3.

## Managers and valets

A manager or valet is not a wrestler. Its profile has bit `0x20000000000` in the word at `+0x38`, which `func_800BA770`
turns into the wrestler flag `0x1` at the start of a match. With that flag it cannot grapple or block, it starts on the
floor (`func_800BAC30`), and other code treats it as a ringside companion (`func_800A9D5C`, for one). The move tables
checked (`0x801`, `0x901`, `0x903`, `0x905`) have strikes but no grapple moves. All managers carry the bit, and the
valets `0x901`, `0x902`, `0x903` and `0x905`; Sister Sherri (`0x904`) uses Sting's profile instead. Bit `0x2` of the
same word makes the character take double damage (flag `0x8`): two managers, the valets `0x903` and `0x905`, and the
wrestler Eric Bischoff (`0x20D`).

## Names no character uses

Three complete name entries sit in the data, but no table and no code points at them: `0x8003A164` (id `0x906`,
"WHITE"), `0x8003A198` (id `0x907`, "RED") and `0x8003A1D0` (id `0x908`, "DRIVER"). Only `0x906` is a character; bank 9
ends at `0x906`, so `0x907` and `0x908` have no model, moves or costume. "DRIVER" may have been meant for the truck
driver of the intro, who is `0x905`, filed as a valet named "Woman".

## The list

Group is the select-screen page or the table the name is in. The pages' names are those of the game's roster as fan
lists give it (Giant Bomb, The Smackdown Hotel): nWo White (nWo Hollywood), nWo Red (the Wolfpac), Raven's Flock, WCW 1,
WCW 2, WCW 3, Cruiserweights, EWF and DAW, which match the game's pages wrestler for wrestler. EWF and DAW are the
game's made-up promotions, whose wrestlers stand in for Japanese wrestlers. A character with no name is in no table, so
the menus never offer it.

### The Profile column

A character is made of two halves:

- **How it looks**: its body, face, hair, costumes and colours. The game finds these by the character's id.
- **How it fights**: three pieces of data that the game loads for it before a match.

The ROM keeps its data in 7,657 numbered pieces, which the code calls resources. The three that decide how a character
fights always sit next to each other, in this order:

| Piece | What it holds | Sting's |
| :-- | :-- | :-- |
| the profile | speed, strength and toughness, how fast health comes back, and whether the character is a wrestler or a manager or valet | `0x1F7` |
| the move table | which move each button gives, standing, in a grapple, on the ground and so on | `0x1F8` |
| the animations | how the body moves in each move | `0x1F9` |

The Profile column gives the number of the first piece, the profile; the other two are the next two numbers. So:

- Two characters with the same number fight exactly alike, whatever they look like. Thirteen show `0x1F7`, Sting's:
  Sting himself, eleven characters without a name, and Sister Sherri. They are Sting's fighting data under other looks.
- A number of its own means a way of fighting of its own. `0x20A` shows `0x1C7`: it has its own three pieces, close to
  Sting's.

[profiles.md](profiles.md) says what is inside a profile, byte by byte, and lists all 76 with their values.

| Id | Long name | Short name | Group | Profile | Notes |
| :-- | :-- | :-- | :-- | :-- | :-- |
| `0x001` | Sting | Sting | nWo Red | `0x1F7` |  |
| `0x002` | Giant | Giant | nWo White | `0x167` |  |
| `0x003` | Lex Luger | Luger | nWo Red | `0x1A9` |  |
| `0x004` | Diamond Dallas Page | DDP | WCW 1 | `0x14F` |  |
| `0x005` | Rick Steiner | R. Steiner | WCW 1 | `0x1DC` |  |
| `0x006` |  |  |  | `0x1F7` | no name; Sting's profile, moves and animations |
| `0x007` | Roddy Piper | Piper | WCW 1 | `0x1D0` |  |
| `0x008` | Bret Hart | Hart | WCW 1 | `0x143` |  |
| `0x009` | Chris Benoit | Benoit | WCW 1 | `0x137` |  |
| `0x00A` | Goldberg | Goldberg | WCW 1 | `0x16D` |  |
| `0x00B` | Booker T | Booker | WCW 1 | `0x140` |  |
| `0x00C` | Disco Inferno | Disco | WCW 2 | `0x155` |  |
| `0x101` | Fit Finley | Finley | WCW 1 | `0x161` |  |
| `0x102` |  |  |  | `0x1F7` | no name; Sting's profile, moves and animations |
| `0x103` |  |  |  | `0x1F7` | no name; Sting's profile, moves and animations |
| `0x104` |  |  |  | `0x1F7` | no name; Sting's profile, moves and animations |
| `0x105` | Meng | Meng | WCW 2 | `0x1AF` |  |
| `0x106` | Barbarian | Barbarian | WCW 3 | `0x134` |  |
| `0x107` | Larry Zbysko | Zbysko | WCW 3 | `0x20C` |  |
| `0x108` | Stevie Ray | S. Ray | WCW 3 | `0x1F4` |  |
| `0x109` |  |  |  | `0x1F7` | no name; Sting's profile, moves and animations |
| `0x10A` |  |  |  | `0x1F7` | no name; Sting's profile, moves and animations |
| `0x10B` | British Bulldog | Bulldog | WCW 2 | `0x149` |  |
| `0x10C` |  |  |  | `0x1F7` | no name; Sting's profile, moves and animations |
| `0x10D` | Yugi Nagata | Nagata | WCW 3 | `0x1BB` |  |
| `0x10E` | Jim Neidhart | Neidhart | WCW 2 | `0x1C1` |  |
| `0x10F` | Alex Wright | Wright | Cruiserweights | `0x12B` |  |
| `0x201` | Hollywood Hogan | Hollywood | nWo White | `0x17F` |  |
| `0x202` | Macho Man Randy Savage | Macho | nWo Red | `0x1EB` |  |
| `0x203` | Kevin Nash | Nash | nWo Red | `0x1BE` |  |
| `0x204` | Scott Hall | Hall | nWo White | `0x173` |  |
| `0x205` | Buff Bagwell | Bagwell | nWo White | `0x12E` |  |
| `0x206` | Scott Steiner | S. Steiner | nWo White | `0x1EE` |  |
| `0x207` | Curt Hennig | Hennig | nWo White | `0x17C` |  |
| `0x208` | Konnan | K-Dawg | nWo Red | `0x1A0` |  |
| `0x209` | Scott Norton | Norton | nWo White | `0x1C4` |  |
| `0x20A` |  |  |  | `0x1C7` | no name; Sting's head and face (its costume pictures are copies of Sting's first costume), its face paint white and black by its own colours (Sting's alternate face paint, as the intro's Sting wears; his first look's is red), on a large body in a black singlet and boots like Giant's; its own profile, moves and animations, close to Sting's |
| `0x20B` |  |  |  | `0x1F7` | no name; Sting's profile, moves and animations |
| `0x20C` | Brian Adams | Adams | nWo White | `0x146` |  |
| `0x20D` | Eric Bischoff | Bischoff | nWo White | `0x13A` | takes double damage (profile bit 0x2) |
| `0x301` | Ultimo Dragon | Ultimo | Cruiserweights | `0x158` |  |
| `0x302` | Eddy Guerrero | Eddy | Cruiserweights | `0x15B` |  |
| `0x303` | Chris Jericho | Jericho | Cruiserweights | `0x185` |  |
| `0x304` | Rey Mysterio Jr. | Rey | Cruiserweights | `0x1B8` |  |
| `0x305` | Juventud Guerrera | Juvi | Cruiserweights | `0x18E` |  |
| `0x306` | Dean Malenko | Malenko | Cruiserweights | `0x1AC` |  |
| `0x307` | Chavo Guerrero Jr. | Chavo | Cruiserweights | `0x14C` |  |
| `0x308` | La Parka | La Parka | WCW 3 | `0x1A3` |  |
| `0x309` | Psychosis | Psychosis | Cruiserweights | `0x1D3` |  |
| `0x30A` |  |  |  | `0x1F7` | no name; Sting's profile, moves and animations |
| `0x401` | Glacier | Glacier | WCW 2 | `0x16A` |  |
| `0x402` |  |  |  | `0x1F7` | no name; Sting's profile, moves and animations |
| `0x403` | Wrath | Wrath | WCW 3 | `0x209` |  |
| `0x404` | Kanyon | Kanyon | WCW 2 | `0x1B5` | named Mortis in variants 1 and 3 |
| `0x501` | Raven | Raven | Raven's Flock | `0x1D6` |  |
| `0x502` | Saturn | Saturn | WCW 2 | `0x1E8` |  |
| `0x503` | Kidman | Kidman | Raven's Flock | `0x194` |  |
| `0x504` | Riggs | Riggs | Raven's Flock | `0x1DF` |  |
| `0x505` | Van Hammer | Hammer | WCW 2 | `0x176` |  |
| `0x506` | Sick Boy | Sick Boy | Raven's Flock | `0x1F1` |  |
| `0x507` | Lodi | Lodi | Raven's Flock | `0x1A6` |  |
| `0x508` | Reese | Reese | Raven's Flock | `0x1D9` |  |
| `0x601` | AKI man | AKI man | EWF | `0x1B2` | named THQ man in variants 1 and 3 |
| `0x602` | Shogun | Shogun | EWF | `0x191` |  |
| `0x603` | Executioner | Execution | EWF | `0x19D` |  |
| `0x604` | Dr. Frank | Dr. Frank | EWF | `0x18B` |  |
| `0x605` | Jekel | Jekel | EWF | `0x203` |  |
| `0x606` | Maya Inca Boy | MIB | EWF | `0x1FA` |  |
| `0x701` | Hawk Hana | Hana | DAW | `0x1FD` |  |
| `0x702` | Kim Chee | Kim | DAW | `0x19A` |  |
| `0x703` | Dake Ken | Ken | DAW | `0x1CA` |  |
| `0x704` | Brickowski | Brickowski | DAW | `0x164` |  |
| `0x705` | Ming Chee | Ming Chee | DAW | `0x170` |  |
| `0x706` | Han Zo Mon | Han Zo Mon | DAW | `0x179` |  |
| `0x801` | Eric Bischoff | Bischoff | manager | `0x13D` |  |
| `0x802` | Onoo | Onoo | manager | `0x1CD` |  |
| `0x803` | Jimmy Hart | Hart | manager | `0x188` |  |
| `0x804` | Rick Rude | Rude | manager | `0x1E5` |  |
| `0x805` | Dusty Rhodes | Rhodes | manager | `0x1E2` |  |
| `0x806` | Ted Debisas | Debisas | manager | `0x152` | takes double damage |
| `0x807` | James Bandenderg | Bandenderg | manager | `0x131` | takes double damage |
| `0x808` | Vincent | Vincent | manager | `0x200` |  |
| `0x901` | Elizabeth | Elizabeth | valet | `0x15E` |  |
| `0x902` | Kimberly | Kimberly | valet | `0x197` |  |
| `0x903` | Jackreen | Jackreen | valet | `0x182` | the intro's Sting in white face paint and a trench coat, with a bat (look 6); takes double damage |
| `0x904` | Sister Sherri | Sherri | valet | `0x1F7` | Sting's profile, moves and animations |
| `0x905` | Woman | Woman | valet | `0x206` | the truck driver of the intro (look 31); takes double damage |
| `0x906` |  |  |  | `0x1F7` | no name; Sting's profile, moves and animations |

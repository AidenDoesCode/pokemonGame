/******************************************************************************
Fall 2024 Programming Foundations I
Author: Aiden Ramsey
Date: November 13, 2024
Purpose: Implement the Trainer class
*******************************************************************************/

#include "Trainer.h"

using namespace std;

// -------------------------------------------------
// Name: Trainer
// Parameters: none
// Returns: none
// Purpose: Constructor. Initializes member variables.
// -------------------------------------------------
Trainer::Trainer()
{
	name = "";
	numPokemon = 0;

	for (int i = 0; i < POKEMON_MAX; i++)
	{
		pokemon[i] = "";
	}

	for (int i = 0; i < INVENTORY_MAX; i++)
	{
		inventory[i] = 0;
	}
}



// -------------------------------------------------
// Name: Trainer
// Parameters: userName: pass-by-value, the name of the player
//			   starter: pass-by-value, the name of the starter pokemon
// Returns: none
// Purpose: Constructor. Initializes member variables to parameters.
// -------------------------------------------------
Trainer::Trainer(const string userName, const string starter)
{
    name = userName;
    numPokemon = 1;
    pokemon[0] = starter;
    for (int i = 1; i < POKEMON_MAX; i++)
	{
		pokemon[i] = "";
	}
    for (int i = 0; i < INVENTORY_MAX; i++)
	{
		inventory[i] = 0;
	}
}


// -------------------------------------------------
// Name: Trainer
// Parameters: other: pass-by-reference, Trainer, object to be copied from
// Returns: none
// Purpose: Copy constructor. Initializes member variables to other Trainer's member variables.
// -------------------------------------------------
Trainer::Trainer(const Trainer& other)
{
    name = other.name;
    numPokemon = other.numPokemon;
    for (int i = 0; i < POKEMON_MAX; i++)
    {
        pokemon[i] = other.pokemon[i];
    }
    for (int i = 0; i < INVENTORY_MAX; i++)
    {
        inventory[i] = other.inventory[i];
    }
}



// -------------------------------------------------
// Name: ~Trainer
// Parameters: none
// Returns: none
// Purpose: Destructor. Dellocates memory.
// -------------------------------------------------
Trainer::~Trainer()
{
}

// -------------------------------------------------
// Name: getName
// Parameters: none
// Returns: string, the trainer's name
// Purpose: Gets the private name variable.
// -------------------------------------------------
string Trainer::getName() const
{
    return name;
}



// -------------------------------------------------
// Name: getNumPokemon
// Parameters: none
// Returns: int, number of pokemon
// Purpose: Gets the number of Pokemon the user has.
// -------------------------------------------------
int Trainer::getNumPokemon() const
{
    return numPokemon;
}



// -------------------------------------------------
// Name: getItemAmount
// Parameters: index: pass-by-value, int
// Returns: int, number of specific item
// Purpose: Gets the amount of a given item the user has.
// -------------------------------------------------
int Trainer::getItemAmount(const int index) const
{
    return inventory[index];
}



// -------------------------------------------------
// Name: getPokemon
// Parameters: index: pass-by-value, int
// Returns: string, name of the pokemon at the index
// Purpose: Gets the name of a pokemon the player has.
// -------------------------------------------------
string Trainer::getPokemon(const int index) const
{
    return pokemon[index];
}



// -------------------------------------------------
// Name: setName
// Parameters: userName: pass-by-value, string
// Returns: none
// Purpose: Sets the name of the trainer.
// -------------------------------------------------
void Trainer::setName(const string userName)
{
    name = userName;
}



// -------------------------------------------------
// Name: useItem
// Parameters: index: pass-by-value, int
// Returns: none
// Purpose: Uses the item at the specified index.
// -------------------------------------------------
void Trainer::useItem(const int index)
{
    inventory[index] = inventory[index] - 1;
}


// -------------------------------------------------
// Name: removePokemon
// Parameters: index: pass-by-value, int
// Returns: none
// Purpose: Removes Pokemon at the specified index from lineup, and moves up the other pokemon so there's not an empty slot
// -------------------------------------------------
void Trainer::removePokemon(const int index)
{
	for(int i = index; i < numPokemon-1; i++)
		pokemon[i] = pokemon[i+1];
	numPokemon--;
	pokemon[numPokemon] = "";
}

// -------------------------------------------------
// Name: printStats
// Parameters: none
// Returns: none
// Purpose: Prints the trainer's stats to the screen
// -------------------------------------------------
void Trainer::printStats() const
{
	cout << "Name: " << name << endl;
	cout << "numPokemon: " << numPokemon << endl;
	cout << "Inventory: " << endl;
	cout << "\t(" << inventory[POKE_BALL] << ") Poke Ball(s)" << endl;
	cout << "\t(" << inventory[ULTRA_BALL] << ") Ultra Ball(s)" << endl;
	cout << "\t(" << inventory[REVIVE] << ") Revives(s)" << endl;
	cout << "Pokemon: ";
	for (int i = 0; i < numPokemon; i++)
		cout << pokemon[i] << ", ";
	cout << '\n' << endl;
}

// -------------------------------------------------
// Name: writeFile
// Parameters: filename: pass-by-value, the name of the file
// Returns: none
// Purpose: Prints the trainer's stats to a file
// -------------------------------------------------
void Trainer::writeFile(const string filename)
{
    ofstream outputFile; //creates a new output file
    outputFile.open(filename); //opens the output file with the filename
    if (outputFile.is_open()) {
       // File opened successfully, proceed with operations
       outputFile << "Username: " << name << endl;
       outputFile << "Pokemon: ";
        for (int i = 0; i < POKEMON_MAX; i++)
        {
            if(pokemon[i] == "")
            {
                break;
            }
            outputFile << pokemon[i] << ", ";
            
        }
        outputFile << endl;
        outputFile << "Inventory: ";
        for (int i = 0; i < INVENTORY_MAX; i++)
        {
            outputFile << inventory[i];
            if (i == 0)
            {
                outputFile << " Poke Balls, ";
            }
            if (i == 1)
            {
                outputFile << " Ultra Balls, ";
            }
            if (i == 2)
            {
                outputFile << " Revives\n";
            }
        }
        outputFile << endl;
        outputFile.close(); //Closes the file
   } else {
       // Handle file opening error
       cout << "Error opening file";
   }
    
}




// -------------------------------------------------
// Name: hasPokemonSpace
// Parameters: none
// Returns: bool, whether or not the trainer has space for another pokemon
// Purpose: Returns true if the trainer has space for another pokemon. Returns false if not.
// -------------------------------------------------
bool Trainer::hasPokemonSpace() const
{
    for (int i = 0; i < POKEMON_MAX; i++)
    {
        if (pokemon[i] == "")
        {
            return true;
        }
    }
    return false;
}



// -------------------------------------------------
// Name: addPokemon
// Parameters: pokemonName: pass-by-value, string, the name of the new pokemon
// Returns: none
// Purpose: Adds a pokemon to the trainer's pokemon inventory.
// -------------------------------------------------
void Trainer::addPokemon(const string pokemonName)
{
    if (hasPokemonSpace())  // Step 1: Check if there is space available
    {
        for (int i = 0; i < POKEMON_MAX; i++)  // Step 2: Loop through all slots
        {
            if (pokemon[i] == "")  // Step 3: Check if the current slot is empty
            {
                pokemon[i] = pokemonName;  // Step 4: Add the Pokémon to the first empty slot
                numPokemon++;  // Step 5: Increment the number of Pokémon
                break;  // Step 6: Exit the loop after adding to the first empty slot
            }
        }
    }
    else
    {
        std::cout << "No space left for more Pokémon!" << std::endl;  // Handle case when no space is available
    }
}


// -------------------------------------------------
// Name: addItem
// Parameters: index: pass-by-value, the index of the item the trainer picked up
// Returns: bool, whether or not the item could be added
// Purpose: If the trainer has space, add an item. Otherwise don't.
// -------------------------------------------------
bool Trainer::addItem(const int index)
{
    if (inventory[index] < INVENTORY_MAX)
    {
        inventory[index] = inventory[index] + 1;
        return true;
    }
    
    else
    {
        cout << "Error, couldn't add an item at slot " << index << ". This slot is full. \n";
        return false;
    }
}



//Aiden Ramsey
//PF1
//November 13, 2024



#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <string>
#include "Trainer.h"  // Ensure Trainer class is properly defined and included

using namespace std;

// Wild Pokémon list size
const int WILD_POKEMON_LIST_SIZE = 25;

// Error checking for input of 'y' or 'n'
char charInputCheck() {
    char input;
    cout << ">> "; cin >> input;
    while (input != 'y' && input != 'n') {
        cout << "Please enter either 'y' or 'n'.\n>> ";
        cin >> input;
    }
    return input;
}

// Function to pick a Pokémon
int pickPokemon(Trainer &player) {
    int pokemonChoice = 0;
    int numPokemon = player.getNumPokemon();
    
    // Display Pokémon choices
    for (int i = 0; i < numPokemon; ++i) {
        cout << i + 1 << ") " << player.getPokemon(i) << endl;
    }

    // Get user choice
    cin >> pokemonChoice;
    
    // Error check to ensure a valid choice
    while (pokemonChoice < 1 || pokemonChoice > numPokemon) {
        cout << "Invalid choice, please input again >> ";
        cin >> pokemonChoice;
    }
    
    return pokemonChoice - 1;  // Return zero-indexed value
}

// Generate both a wild Pokémon and an item
void generateEncounter(string pokeList[], string &encounteredPokemon, string &pickedUpItem) {
    srand(time(NULL));
    int randomNum = rand() % WILD_POKEMON_LIST_SIZE;
    encounteredPokemon = pokeList[randomNum];
    
    randomNum = rand() % Trainer::INVENTORY_MAX;
    switch (randomNum) {
        case 0:
            pickedUpItem = "Poke Ball";
            break;
        case 1:
            pickedUpItem = "Ultra Ball";
            break;
        case 2:
            pickedUpItem = "Revive";
            break;
        default:
            pickedUpItem = "Poke Ball";
    }
}

// Function to read the Pokémon list and store it into an array
void readFile(string pokemonList[WILD_POKEMON_LIST_SIZE], string fileName) {
    ifstream inputFile;
    inputFile.open(fileName);
    if (inputFile.is_open()) {
        for (int i = 0; i < WILD_POKEMON_LIST_SIZE; i++) {
            getline(inputFile, pokemonList[i]);
        }
        inputFile.close();
    } else {
        cout << "Error opening " << fileName << ".";
    }
}

int main() {
    string wildPokemon = "";
    string item = "";
    bool stillPlaying = true;
    char input = 'a';
    int choice = 0;
    int pokemonChoice = 0;
    string pokemonList[WILD_POKEMON_LIST_SIZE];
    char userChoice = ' ';

	//uncomment each of the tests as you finish writing the code in Trainer.cpp
	cout << "Testing readFile()...\n" << endl;
	readFile(pokemonList, "PokemonList.txt");

	cout << "Testing default constructor..." << endl;
	Trainer player;
	player.printStats();

	cout << "Testing parameterized constructor..." << endl;
	Trainer misty("Misty", "Psyduck");
    misty.printStats();

	cout << "Testing copy constructor..." << endl;
	Trainer misty2(misty);
    misty2.printStats();

	cout << "Testing setName()..." << endl;
	player.setName("Ash");
	player.printStats();

	cout << "Testing addPokemon()..." << endl;
	player.addPokemon("Pikachu");
	player.printStats();

	cout << "Testing addItem()..." << endl;
	player.addItem(Trainer::POKE_BALL);
    player.addItem(Trainer::ULTRA_BALL);
	player.addItem(Trainer::REVIVE);
	player.printStats();

	cout << "Testing generateEncounter()..." << endl;
	generateEncounter(pokemonList, wildPokemon, item);
	cout << "wildPokemon: " << wildPokemon << endl;
	cout << "item: " << item << endl;
	cout << endl;

    // Game loop starting
    cout << "Game loop starting...\n";
    while (stillPlaying) {
        // Generate an encounter to get random Pokémon and item
        generateEncounter(pokemonList, wildPokemon, item);

        // Item encounter
        cout << "You found a(n) " << item << "! Do you want to keep it? y/n\n";
        userChoice = charInputCheck();
        if (userChoice == 'y') {
            int itemIndex = -1;
            if (item == "Revive") itemIndex = 2;
            if (item == "Ultra Ball") itemIndex = 1;
            if (item == "Poke Ball") itemIndex = 0;
            
            bool success = player.addItem(itemIndex);
            if (success) {
                cout << "Successfully added " << item << " to your inventory! \n";
            }
        }
        if (userChoice == 'n')
        {
            cout << "You put the " << item << " back. \n";
        }

        // Print stats
        player.printStats();

        // Generate steps
        int numSteps = rand() % 10 + 1;
        for (int i = 1; i <= numSteps; i++) {
            if (numSteps == 1)
                cout << "You've taken 1 step.\n";
            else
                cout << "You've taken " << i << " steps." << endl;
        }

        // Pokémon encounter
        cout << "You've encountered a(n) " << wildPokemon << "! \n";
        cout << "Do you want to fight it? y/n\n";
        userChoice = charInputCheck(); //if the user wants to fight the pokemon
        if (userChoice == 'y') 
        {
            int win = rand() % 2;  // Random battle outcome
            cout << "Which Pokémon do you want to use? \n";
            pokemonChoice = pickPokemon(player);
            cout << "You picked " << player.getPokemon(pokemonChoice) << "! \n";
            if (win == 1) {
                cout << "You won! Do you want to catch the " << wildPokemon << "? y/n\n";
                userChoice = charInputCheck();
                if (userChoice == 'y') {
                    if (player.getItemAmount(0) > 0 || player.getItemAmount(1) > 0) //if the user has more than one pokeball
                    {
                        cout << "What ball do you want to use? \n";
                        if (player.getItemAmount(0) > 0 && player.getItemAmount(1) > 0) 
                        {
                            cout << "1) Poke Ball (" << player.getItemAmount(0) << " remaining) \n";
                            cout << "2) Ultra Ball (" << player.getItemAmount(1) << " remaining) \n";
                            cin >> choice;
                            if (choice == 1) //if the user choses the regular pokeball
                            {
                                player.useItem(0);
                                cout << "You caught " << wildPokemon << "! \n";
                                player.addPokemon(wildPokemon);
                            }
                            if (choice == 2) //if the user choses the ultra ball
                            {
                                player.useItem(1);
                                cout << "You caught " << wildPokemon << "! \n";
                                player.addPokemon(wildPokemon);
                            }
                        }
                        else if (player.getItemAmount(0) > 0 && player.getItemAmount(1) == 0) //if the user only has pokeballs
                        {
                            cout << "1) Poke Ball (" << player.getItemAmount(0) << " remaining) \n";
                            cin >> choice;
                            while (choice != 1)
                            {
                                cout << "ERROR, you only have one pokeball choice, please try again >> ";
                                cin >> choice;
                            }
                            if (choice == 1) 
                            {
                                player.useItem(0);
                                cout << "You caught " << wildPokemon << "! \n";
                                player.addPokemon(wildPokemon);
                            }
                        }   
                        else if (player.getItemAmount(1) > 0 && player.getItemAmount(0) == 0) //if the user only has ultra balls
                        {
                            cout << "1) Ultra Ball (" << player.getItemAmount(1) << " remaining) \n";
                            cin >> choice;
                            while (choice != 1)
                            {
                                cout << "ERROR, you only have one pokeball choice, please try again >> ";
                                cin >> choice;
                            }
                            if (choice == 1) 
                            {
                                player.useItem(1);
                                cout << "You caught " << wildPokemon << "! \n";
                                player.addPokemon(wildPokemon);
                            }
                        }
                    }
                    else //if the user has no pokeballs
                    {
                            cout << "You have no Pokéballs to use.\n";
                            userChoice = 'n';
                    }
                }
                if (userChoice == 'n') //if the user doesn't want to catch the pokemon
                {
                    cout << "You leave the wild " << wildPokemon << " and continue on your way. \n";
                }
            } 
            else //if the user loses the battle
            {
                cout << "Oh No! " << player.getPokemon(pokemonChoice) << " fainted and the " << wildPokemon << " escaped! Use a Revive? y/n\n";
                userChoice = charInputCheck();
                if (userChoice == 'y') 
                {
                    if (player.getItemAmount(2) > 0) 
                    {
                        player.useItem(2); // Revive the Pokémon
                        cout << player.getPokemon(pokemonChoice) << " was healed. " << player.getItemAmount(2) << " Revive(s) remaining. \n";
                    } else 
                    {
                        cout << "You have no revives remaining. \n";
                        userChoice = 'n';
                    }
                }
                if (userChoice == 'n') 
                {
                    cout << player.getPokemon(pokemonChoice) << " was transferred to Professor Oak.\n";
                    player.removePokemon(pokemonChoice); // Remove the fainted Pokémon
                }
            }
        }
        
        //!!! IMPLEMENT IF THE USER DOESN"T WANT TO FIGHT
        if (userChoice == 'n')
        {
            
        }

        // Check if the player has no Pokémon
        if (player.getNumPokemon() == 0) 
        {
            cout << "You have no Pokémon left! Game over.\n";
            stillPlaying = false;
            break;
        }

        // Ask the player if they want to continue playing
        cout << "Do you want to keep playing? y/n\n";
        input = charInputCheck();
        if (input == 'n') 
        {
            stillPlaying = false;
        }
    }

    //create a unique filename with number of seconds passed since Jan 1, 1970 so multiple
	//runs of the program will save to different files
	string outputFilename = "player-";
	outputFilename.append(std::to_string(time(0)));
	outputFilename.append(".txt");

	//save to file
	
	player.writeFile(outputFilename);
	cout << "Your player information has been saved to " << outputFilename << ". Until next time!\n";
    return 0;
}

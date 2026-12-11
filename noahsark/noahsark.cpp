// noahsark.cpp : This file contains the 'main' function. Program execution begins and ends there.
//to game-ize this im thinking i could implement some guessing game or recycle my code from this unit 
//Also i could add feed units, bc as it stands the animals dont face any risk, feed adds both realizm and risk
//building off the idea of feed, all animals die a month without feed bc its a whole month... 
//additionally mammels eat the fish and birds instead of running out of feed and dying
//before i do that i need to be able to print the animals to a file AND recover that file, update and override as needed 
// the file is a text file and is how the game will save and load the animals, 
// it will also be used to print the animals to a file for the user to see
//create objects as a time varial passes so more animals are added to the arc 
// every animal has a personal age counter that increases with time and can be used to determine when they die of old age
// 
//for the birth giving mechanic i could use the random number generator even or odd 
// i could potentially reuse the random number generator all throughout the project 
// ill game-ize later but potential uses are; A number guesser, 
// it punishies an animal with death and rewards you with feed
//code begins here 

// noahsark.cpp
// Noah's Ark Inventory Application
// CIS 142 - Programming Assignment #8

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <fstream>
#include <sstream>
#include <random>
#include <limits>

#include <ctime>
#include <cstdlib>

using namespace std;

// --------------------------------------------------
// RANDOM NUMBER GENERATOR
// --------------------------------------------------

string Randomnumber1()
{


	unsigned int myseed = time((int)(0));
	srand(myseed);
	int randNumber = rand() % 100 + 1;
	
}
;

// --------------------------------------------------
// RANDOM NUMBER GENERATOR
// --------------------------------------------------

mt19937 rng(random_device{}());

string RandomGender()
{
    uniform_int_distribution<int> distribution(0, 1);

    return distribution(rng) == 0 ? "Male" : "Female";
}

// --------------------------------------------------
// BASE ANIMAL CLASS
// --------------------------------------------------

class Animal
{
private:
    string Gender;
    string Species;
    string Name;
    int Age;
    int MonthsSinceBirth;

public:

    Animal(string gender, string species, string name,
        int age, int monthsSinceBirth = 0)
        : Gender(gender),
        Species(species),
        Name(name),
        Age(age),
        MonthsSinceBirth(monthsSinceBirth)
    {
    }

    virtual ~Animal() = default;

    string getGender() const { return Gender; }
    string getSpecies() const { return Species; }
    string getName() const { return Name; }

    int getAge() const { return Age; }

    int getMonthsSinceBirth() const
    {
        return MonthsSinceBirth;
    }

    void setMonthsSinceBirth(int months)
    {
        MonthsSinceBirth = months;
    }

    virtual string getCategory() const = 0;

    virtual int getBirthInterval() const = 0;

    // Increase age and reproductive timer.
    virtual void CalculateTotalAge(int months)
    {
        Age += months;
        MonthsSinceBirth += months;
    }

    virtual void DisplayInfo() const
    {
        cout << "I am a " << Gender << " "
            << Species << ", "
            << Age << " months old."
            << endl;
    }
};

// --------------------------------------------------
// MAMMAL CLASS
// --------------------------------------------------

class Mammal : public Animal
{
public:

    Mammal(string gender, string species, string name,
        int age, int monthsSinceBirth = 0)
        : Animal(gender, species, name, age, monthsSinceBirth)
    {
    }

    string getCategory() const override
    {
        return "Mammal";
    }

    int getBirthInterval() const override
    {
        return 12;
    }
};

// --------------------------------------------------
// FISH CLASS
// --------------------------------------------------

class Fish : public Animal
{
public:

    Fish(string gender, string species, string name,
        int age, int monthsSinceBirth = 0)
        : Animal(gender, species, name, age, monthsSinceBirth)
    {
    }

    string getCategory() const override
    {
        return "Fish";
    }

    int getBirthInterval() const override
    {
        return 6;
    }
};

// --------------------------------------------------
// BIRD CLASS
// --------------------------------------------------

class Bird : public Animal
{
public:

    Bird(string gender, string species, string name,
        int age, int monthsSinceBirth = 0)
        : Animal(gender, species, name, age, monthsSinceBirth)
    {
    }

    string getCategory() const override
    {
        return "Bird";
    }

    int getBirthInterval() const override
    {
        return 9;
    }
};

// --------------------------------------------------
// ANIMAL FACTORY
// Creates the correct animal when loading a file
// or adding a newborn.
// --------------------------------------------------

unique_ptr<Animal> CreateAnimal(
    string category,
    string gender,
    string species,
    string name,
    int age,
    int monthsSinceBirth = 0)
{
    if (category == "Mammal")
    {
        return make_unique<Mammal>(
            gender, species, name, age, monthsSinceBirth);
    }

    if (category == "Fish")
    {
        return make_unique<Fish>(
            gender, species, name, age, monthsSinceBirth);
    }

    if (category == "Bird")
    {
        return make_unique<Bird>(
            gender, species, name, age, monthsSinceBirth);
    }

    return nullptr;
}

// --------------------------------------------------
// GLOBAL GAME VARIABLES
// --------------------------------------------------

const int MAX_ANIMALS = 50;
const int WINNING_MONTH = 36;

int months = 0;

vector<unique_ptr<Animal>> Ark;

// Species that must remain represented on the ark.
const vector<string> SpeciesList =
{
    "cat",
    "dog",
    "goldfish",
    "shark",
    "eagle",
    "parakeet"
};

// --------------------------------------------------
// INITIAL ANIMAL INVENTORY
// --------------------------------------------------

void InitializeArk()
{
    Ark.clear();

    // Mammals
    Ark.push_back(CreateAnimal(
        "Mammal", "Male", "cat", "Cat 1", 0));

    Ark.push_back(CreateAnimal(
        "Mammal", "Female", "cat", "Cat 2", 0));

    Ark.push_back(CreateAnimal(
        "Mammal", "Male", "dog", "Dog 1", 0));

    Ark.push_back(CreateAnimal(
        "Mammal", "Female", "dog", "Dog 2", 0));

    // Fish
    Ark.push_back(CreateAnimal(
        "Fish", "Male", "goldfish", "Goldfish 1", 0));

    Ark.push_back(CreateAnimal(
        "Fish", "Female", "goldfish", "Goldfish 2", 0));

    Ark.push_back(CreateAnimal(
        "Fish", "Male", "shark", "Shark 1", 0));

    Ark.push_back(CreateAnimal(
        "Fish", "Female", "shark", "Shark 2", 0));

    // Birds
    Ark.push_back(CreateAnimal(
        "Bird", "Male", "eagle", "Eagle 1", 0));

    Ark.push_back(CreateAnimal(
        "Bird", "Female", "eagle", "Eagle 2", 0));

    Ark.push_back(CreateAnimal(
        "Bird", "Male", "parakeet", "Parakeet 1", 0));

    Ark.push_back(CreateAnimal(
        "Bird", "Female", "parakeet", "Parakeet 2", 0));
}

// --------------------------------------------------
// DISPLAY INVENTORY
// --------------------------------------------------

void DisplayInventory()
{
    cout << "\n========== ARK INVENTORY ==========\n";

    cout << "Current population: "
        << Ark.size() << "/" << MAX_ANIMALS << endl;

    for (int i = 0; i < Ark.size(); i++)
    {
        cout << "\nAnimal #" << i + 1 << ": ";

        Ark[i]->DisplayInfo();
    }

    cout << "\n===================================\n";
}

// --------------------------------------------------
// CHECK REPRODUCTION AVAILABILITY
// Every species needs at least one male and female.
// --------------------------------------------------

bool CheckSpeciesAvailability()
{
    for (const string& species : SpeciesList)
    {
        bool hasMale = false;
        bool hasFemale = false;

        bool speciesExists = false;

        for (const auto& animal : Ark)
        {
            if (animal->getSpecies() == species)
            {
                speciesExists = true;

                if (animal->getGender() == "Male")
                    hasMale = true;

                if (animal->getGender() == "Female")
                    hasFemale = true;
            }
        }

        if (!speciesExists)
        {
            cout << "\nGAME OVER: "
                << species << " has become extinct!\n";

            return false;
        }

        if (!hasMale || !hasFemale)
        {
            cout << "\nGAME OVER: "
                << species
                << " can no longer reproduce!\n";

            return false;
        }
    }

    return true;
}

// --------------------------------------------------
// CREATE NEW ANIMAL
// --------------------------------------------------

unique_ptr<Animal> CreateBaby(const Animal& parent)
{
    string gender = RandomGender();

    string species = parent.getSpecies();
    string category = parent.getCategory();

    string name = species + " newborn";

    return CreateAnimal(
        category,
        gender,
        species,
        name,
        0,
        0
    );
}

// --------------------------------------------------
// BREEDING SYSTEM
// --------------------------------------------------

void HandleBirths()
{
    // Store births separately so the vector isn't
    // modified while we are looping through it.

    vector<unique_ptr<Animal>> newborns;

    for (const auto& animal : Ark)
    {
        if (animal->getGender() == "Female")
        {
            if (animal->getMonthsSinceBirth() >=
                animal->getBirthInterval())
            {
                if (Ark.size() + newborns.size() < MAX_ANIMALS)
                {
                    newborns.push_back(CreateBaby(*animal));

                    animal->setMonthsSinceBirth(0);

                    cout << "\nA new "
                        << animal->getSpecies()
                        << " has been born!\n";
                }
            }
        }
    }

    // Add newborns to the main inventory.

    for (auto& baby : newborns)
    {
        Ark.push_back(move(baby));
    }

    if (!newborns.empty())
    {
        cout << "\nNew animals added: "
            << newborns.size() << endl;
    }
}

// --------------------------------------------------
// ADVANCE TIME
// --------------------------------------------------

void AdvanceMonth()
{
    cout << "\nAnother month has passed!\n";

    months++;

    // Age all animals already on the ark.

    for (auto& animal : Ark)
    {
        animal->CalculateTotalAge(1);
    }

    // Check for new births.

    HandleBirths();

    // Future addition:
    // Apply optional animal death rules here.
    //
    // Future addition:
    // Apply feeding and predation mechanics here.

}

// --------------------------------------------------
// SAVE INVENTORY TO TEXT FILE
// --------------------------------------------------

void SaveGame()
{
    ofstream file("noahsark.txt");

    if (!file.is_open())
    {
        cout << "\nError: Could not save the game.\n";
        return;
    }

    // Save current month and population.

    file << months << endl;
    file << Ark.size() << endl;

    // Save individual animal information.

    for (const auto& animal : Ark)
    {
        file << animal->getCategory() << "|"
            << animal->getGender() << "|"
            << animal->getSpecies() << "|"
            << animal->getName() << "|"
            << animal->getAge() << "|"
            << animal->getMonthsSinceBirth()
            << endl;
    }

    file.close();

    cout << "\nGame successfully saved!\n";
}

// --------------------------------------------------
// LOAD INVENTORY FROM TEXT FILE
// --------------------------------------------------

bool LoadGame()
{
    ifstream file("noahsark.txt");

    if (!file.is_open())
    {
        cout << "\nNo saved game was found.\n";
        return false;
    }

    int savedMonths;
    int animalCount;

    if (!(file >> savedMonths >> animalCount))
    {
        cout << "\nError: Invalid save file.\n";
        return false;
    }

    file.ignore(numeric_limits<streamsize>::max(), '\n');

    if (savedMonths < 0 ||
        animalCount < 0 ||
        animalCount > MAX_ANIMALS)
    {
        cout << "\nError: Invalid save data.\n";
        return false;
    }

    vector<unique_ptr<Animal>> loadedAnimals;

    string line;

    for (int i = 0; i < animalCount; i++)
    {
        if (!getline(file, line))
        {
            cout << "\nError: Incomplete save file.\n";
            return false;
        }

        stringstream ss(line);

        string category;
        string gender;
        string species;
        string name;
        string ageText;
        string birthText;

        getline(ss, category, '|');
        getline(ss, gender, '|');
        getline(ss, species, '|');
        getline(ss, name, '|');
        getline(ss, ageText, '|');
        getline(ss, birthText, '|');

        try
        {
            int age = stoi(ageText);
            int birthTimer = stoi(birthText);

            if ((gender != "Male" && gender != "Female") ||
                age < 0 ||
                birthTimer < 0)
            {
                cout << "\nError: Invalid animal data.\n";
                return false;
            }

            auto animal = CreateAnimal(
                category,
                gender,
                species,
                name,
                age,
                birthTimer
            );

            if (animal == nullptr)
            {
                cout << "\nError: Unknown animal category.\n";
                return false;
            }

            loadedAnimals.push_back(move(animal));
        }
        catch (...)
        {
            cout << "\nError reading animal information.\n";
            return false;
        }
    }

    Ark = move(loadedAnimals);
    months = savedMonths;

    file.close();

    cout << "\nSaved game successfully loaded!\n";

    return true;
}

// --------------------------------------------------
// MAIN GAME MENU
// --------------------------------------------------

int main()
{
    int choice = 0;

    cout << "====================================\n";
    cout << "       NOAH'S ARK INVENTORY\n";
    cout << "====================================\n";

    // Ask whether the player wants to load a game.

    char loadChoice;

    cout << "\nWould you like to load a saved game? (y/n): ";
    cin >> loadChoice;

    if (loadChoice == 'y' || loadChoice == 'Y')
    {
        if (!LoadGame())
        {
            cout << "\nStarting a new game instead.\n";
            InitializeArk();
        }
    }
    else
    {
        InitializeArk();
    }

    // Main game loop.

    while (true)
    {
        cout << "\nYou have been on the ark for "
            << months << " months.\n";

        cout << "\nWould you like to:\n";
        cout << "1. Let another month pass\n";
        cout << "2. Check inventory\n";
        cout << "3. Quit\n";

        cout << "\nEnter your choice (1, 2, 3): ";

        if (!(cin >> choice))
        {
            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(), '\n');

            cout << "\nInvalid input. Try again.\n";
            continue;
        }

        switch (choice)
        {
        case 1:

            AdvanceMonth();

            // Check whether every species can reproduce.

            if (!CheckSpeciesAvailability())
            {
                SaveGame();
                return 0;
            }

            // Check winning condition.

            if (months >= WINNING_MONTH)
            {
                cout << "\n====================================\n";
                cout << "CONGRATULATIONS!\n";
                cout << "You survived 36 months on the ark!\n";
                cout << "====================================\n";

                SaveGame();

                return 0;
            }

            break;

        case 2:

            DisplayInventory();

            break;

        case 3:

            SaveGame();

            cout << "\nLeaving the ark. Goodbye!\n";

            return 0;

        default:

            cout << "\nInvalid selection. Try again.\n";

            break;
        }
    }

    return 0;
}

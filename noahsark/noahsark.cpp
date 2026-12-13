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
#include <algorithm>
#include <cmath>
#include <iomanip>

using namespace std;

// --------------------------------------------------
// GLOBAL SETTINGS
// --------------------------------------------------

const int MAX_ANIMALS = 50;
const int WINNING_MONTH = 36;
const int STARTING_FEED =96;

int months = 0;
int feedStock = STARTING_FEED;
int totalDeaths = 0;

bool gameOver = false;

vector<unique_ptr<class Animal>> Ark;


mt19937 rng(random_device{}());

// --------------------------------------------------
// ANIMAL BASE CLASS
// --------------------------------------------------

class Animal
{
protected:
    string name;
    string species;
    string gender;
    int age;
    int reproductionTimer;

public:
    Animal(string n, string s, string g, int a = 0, int timer = 0)
        : name(n), species(s), gender(g),
        age(a), reproductionTimer(timer)
    {
    }

    virtual ~Animal() = default;

    virtual string getCategory() const = 0;
    virtual int getBirthInterval() const = 0;

    string getName() const
    {
        return name;
    }

    string getSpecies() const
    {
        return species;
    }

    string getGender() const
    {
        return gender;
    }

    int getAge() const
    {
        return age;
    }

    int getReproductionTimer() const
    {
        return reproductionTimer;
    }

    void setReproductionTimer(int value)
    {
        reproductionTimer = value;
    }

    void ageOneMonth()
    {
        age++;
    }

    void DisplayInfo(int number) const
    {
        cout << "Animal #" << number << ": "
            << "I am a " << gender << " "
            << species << ", "
            << age << " months old.\n";
    }
};

// --------------------------------------------------
// MAMMAL CLASS
// --------------------------------------------------

class Mammal : public Animal
{
public:
    Mammal(string n, string s, string g, int a = 0, int timer = 0)
        : Animal(n, s, g, a, timer)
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
    Fish(string n, string s, string g, int a = 0, int timer = 0)
        : Animal(n, s, g, a, timer)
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
    Bird(string n, string s, string g, int a = 0, int timer = 0)
        : Animal(n, s, g, a, timer)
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
// ANIMAL CREATION FACTORY
// --------------------------------------------------

unique_ptr<Animal> CreateAnimal(
    string category,
    string species,
    string gender,
    int age = 0,
    int timer = 0)
{
    if (category == "Mammal")
    {
        return make_unique<Mammal>(
            species, species, gender, age, timer);
    }

    if (category == "Fish")
    {
        return make_unique<Fish>(
            species, species, gender, age, timer);
    }

    if (category == "Bird")
    {
        return make_unique<Bird>(
            species, species, gender, age, timer);
    }

    return nullptr;
}

// --------------------------------------------------
// CHECK WHETHER AN ANIMAL IS STILL IN THE ARK
// --------------------------------------------------

bool AnimalExists(Animal* animal)
{
    for (const auto& current : Ark)
    {
        if (current.get() == animal)
        {
            return true;
        }
    }

    return false;
}

// --------------------------------------------------
// HANDLE ALL ANIMAL DEATHS IN ONE FUNCTION
// --------------------------------------------------

void KillAnimal(Animal* animal, const string& reason)
{
    auto it = find_if(
        Ark.begin(),
        Ark.end(),
        [animal](const unique_ptr<Animal>& current)
        {
            return current.get() == animal;
        });

    if (it != Ark.end())
    {
        cout << (*it)->getName()
            << " has died. Cause: " << reason << ".\n";

        totalDeaths++;
        feedStock++;

        // Remove the dead animal immediately.
        Ark.erase(it);

        cout << "One feed unit was added to the stockpile.\n";
    }
}

// --------------------------------------------------
// RANDOM ANIMAL DEATH
// USED BY THE GUESSING GAME
// --------------------------------------------------

void KillRandomAnimal()
{

    uniform_int_distribution<int> dist(
        0, static_cast<int>(Ark.size()) - 1);

    Animal* victim = Ark[dist(rng)].get();

    KillAnimal(victim, "guessing-game penalty");
}

// --------------------------------------------------
// INITIALIZE THE ARK
// --------------------------------------------------

void InitializeArk()
{
    Ark.clear();

    months = 0;
    feedStock = STARTING_FEED;
    totalDeaths = 0;
    gameOver = false;

    Ark.push_back(make_unique<Mammal>(
        "Cat", "Cat", "Male"));

    Ark.push_back(make_unique<Mammal>(
        "Cat", "Cat", "Female"));

    Ark.push_back(make_unique<Mammal>(
        "Dog", "Dog", "Male"));

    Ark.push_back(make_unique<Mammal>(
        "Dog", "Dog", "Female"));

    Ark.push_back(make_unique<Fish>(
        "Goldfish", "Goldfish", "Male"));

    Ark.push_back(make_unique<Fish>(
        "Goldfish", "Goldfish", "Female"));

    Ark.push_back(make_unique<Fish>(
        "Shark", "Shark", "Male"));

    Ark.push_back(make_unique<Fish>(
        "Shark", "Shark", "Female"));

    Ark.push_back(make_unique<Bird>(
        "Eagle", "Eagle", "Male"));

    Ark.push_back(make_unique<Bird>(
        "Eagle", "Eagle", "Female"));

    Ark.push_back(make_unique<Bird>(
        "Parakeet", "Parakeet", "Male"));

    Ark.push_back(make_unique<Bird>(
        "Parakeet", "Parakeet", "Female"));

    cout << "\nThe Ark has been initialized!\n";
    cout << "Starting animals: " << Ark.size() << '\n';
    cout << "Starting feed: " << feedStock << '\n';
}

// --------------------------------------------------
// DISPLAY INVENTORY
// --------------------------------------------------

void DisplayInventory()
{
    cout << "\n========== ARK INVENTORY ==========\n";

    cout << "Month: " << months << '\n';
    cout << "Animals currently in Ark: "
        << Ark.size() << '\n';

    cout << "Total animal deaths: "
        << totalDeaths << '\n';

    cout << "Feed stockpile: "
        << feedStock << '\n';

    cout << "\nAnimal Details:\n";

    for (int i = 0; i < static_cast<int>(Ark.size()); i++)
    {
        Ark[i]->DisplayInfo(i + 1);
    }

    cout << "===================================\n";
}

// --------------------------------------------------
// CHECK SPECIES AND REPRODUCTION AVAILABILITY
// --------------------------------------------------

bool CheckSpeciesAvailability()
{
    vector<string> speciesList =
    {
        "Cat", "Dog",
        "Goldfish", "Shark",
        "Eagle", "Parakeet"
    };

    for (const string& species : speciesList)
    {
        bool maleFound = false;
        bool femaleFound = false;

        for (const auto& animal : Ark)
        {
            if (animal->getSpecies() == species)
            {
                if (animal->getGender() == "Male")
                {
                    maleFound = true;
                }

                if (animal->getGender() == "Female")
                {
                    femaleFound = true;
                }
            }
        }

        if (!maleFound || !femaleFound)
        {
            cout << "\nGAME OVER!\n";

            if (!maleFound && !femaleFound)
            {
                cout << species << " has become extinct.\n";
            }
            else
            {
                cout << species
                    << " can no longer reproduce because "
                    << (maleFound ? "the female" : "the male")
                    << " animal is missing.\n";
            }

            return false;
        }
    }

    return true;
}

// --------------------------------------------------
// CREATE A BABY
// --------------------------------------------------

void CreateBaby(Animal* parent)
{
    if (Ark.size() >= MAX_ANIMALS)
    {
        return;
    }

    string gender;

    uniform_int_distribution<int> genderDist(0, 1);

    if (genderDist(rng) == 0)
    {
        gender = "Male";
    }
    else
    {
        gender = "Female";
    }

    string category = parent->getCategory();
    string species = parent->getSpecies();

    Ark.push_back(
        CreateAnimal(category, species, gender));

    cout << "\nA new " << gender << " "
        << species << " was born!\n";
}

// --------------------------------------------------
// HANDLE REPRODUCTION
// --------------------------------------------------

void HandleBirths()
{
    // Save the original number so new babies
    // do not reproduce during this same month.
    size_t originalSize = Ark.size();

    for (size_t i = 0; i < originalSize; i++)
    {
        Animal* animal = Ark[i].get();

        if (animal->getGender() != "Female")
        {
            continue;
        }

        int timer = animal->getReproductionTimer() + 1;

        animal->setReproductionTimer(timer);

        if (timer >= animal->getBirthInterval())
        {
            if (Ark.size() < MAX_ANIMALS)
            {
                CreateBaby(animal);
                animal->setReproductionTimer(0);
            }
            else
            {
                cout << "\nThe Ark is full. "
                    << animal->getSpecies()
                    << " cannot give birth yet.\n";
            }
        }
    }
}

// --------------------------------------------------
// FEED ANIMALS AND HANDLE STARVATION
// --------------------------------------------------

void FeedAnimals()
{
    cout << "\n========== FEEDING TIME ==========\n";

    vector<Animal*> animals;

    for (const auto& animal : Ark)
    {
        animals.push_back(animal.get());
    }

    // Older animals receive food first.
    sort(animals.begin(), animals.end(),
        [](Animal* a, Animal* b)
        {
            return a->getAge() > b->getAge();
        });

    vector<Animal*> unfed;

    // Feed animals using the existing stockpile.
    for (Animal* animal : animals)
    {
        if (feedStock > 0)
        {
            feedStock--;
        }
        else
        {
            unfed.push_back(animal);
        }
    }

    cout << "Animals without food: "
        << unfed.size() << '\n';

    // Track mammals that successfully hunt.
    vector<Animal*> fedMammals;

    for (Animal* animal : unfed)
    {
        if (!AnimalExists(animal))
        {
            continue;
        }

        // Only mammals can hunt.
        if (dynamic_cast<Mammal*>(animal) == nullptr)
        {
            continue;
        }

        Animal* prey = nullptr;

        // Find a fish or bird to hunt.
        for (const auto& candidate : Ark)
        {
            if (dynamic_cast<Fish*>(candidate.get()) != nullptr ||
                dynamic_cast<Bird*>(candidate.get()) != nullptr)
            {
                prey = candidate.get();
                break;
            }
        }

        if (prey != nullptr)
        {
            cout << animal->getName()
                << " hunted a "
                << prey->getSpecies() << ".\n";

            // The prey becomes one feed unit.
            KillAnimal(prey, "hunted by a mammal");

            // The hungry mammal consumes that feed.
            if (feedStock > 0)
            {
                feedStock--;
                fedMammals.push_back(animal);
            }
        }
    }

    // Any animal that remains unfed dies.
    for (Animal* animal : unfed)
    {
        if (!AnimalExists(animal))
        {
            continue;
        }

        if (find(fedMammals.begin(), fedMammals.end(), animal)
            != fedMammals.end())
        {
            continue;
        }

        KillAnimal(animal, "starvation");
    }

    cout << "Remaining feed: " << feedStock << '\n';
    cout << "==================================\n";
}


void PlayGuessingGame()
{
    int minNumber, maxNumber;
    int guess;

    cout << "\n===== GUESSING GAME =====\n";

    cout << "Enter the minimum number: ";
    cin >> minNumber;

    cout << "Enter the maximum number (range up to 100): ";
    cin >> maxNumber;

    // Validate the range
    int rangeSize = maxNumber - minNumber + 1;

    if (rangeSize < 6 || rangeSize > 100)
    {
        cout << "Invalid range! Your range must contain "
            << "at least 6 numbers and no more than 100.\n";
        return;
    }

    // Generate the secret number
    uniform_int_distribution<int> dist(minNumber, maxNumber);
    int secretNumber = dist(rng);

    // Reward starts at 3 times the range size
    double reward = rangeSize * 3.0;

    bool correctGuess = false;

    // Player gets 5 attempts
    for (int attempt = 1; attempt <= 5; attempt++)
    {
        cout << "\nAttempt " << attempt << " of 5\n";
        cout << "Guess the secret number: ";
        cin >> guess;

        if (guess == secretNumber)
        {
            int feedReward = static_cast<int>(reward);

            if (feedReward < 1)
                feedReward = 1;

            feedStock += feedReward;

            cout << "\nCorrect! You earned "
                << feedReward << " feed units!\n";

            correctGuess = true;
            break;
        }
        else if (guess < secretNumber)
        {
            cout << "Too low! Try a higher number.\n";
        }
        else
        {
            cout << "Too high! Try a lower number.\n";
        }

        // Reduce the next attempt's reward by 50%
        reward *= 0.50;
    }

    // If all 5 attempts were incorrect
    if (!correctGuess)
    {
        cout << "\nYou ran out of attempts!\n";
        cout << "The secret number was: " << secretNumber << endl;

        cout << "Two random animals will be removed from the Ark.\n";

        for (int i = 0; i < 2; i++)
        {
            if (Ark.empty())
                break;

            KillRandomAnimal();
        }

        // Check whether the Ark can still reproduce
        if (!CheckSpeciesAvailability())
        {
            gameOver = true;
        }
    }
}

// --------------------------------------------------
// ADVANCE THE GAME BY ONE MONTH
// --------------------------------------------------

void AdvanceMonth()
{
    if (gameOver)
    {
        return;
    }

    months++;

    cout << "\n========== MONTH " << months
        << " ==========\n";

    // Age every animal currently in the Ark.
    for (const auto& animal : Ark)
    {
        animal->ageOneMonth();
    }

    // Females may give birth.
    HandleBirths();

    // Feed the animals and handle deaths.
    FeedAnimals();

    // Check for extinction or inability to reproduce.
    if (!CheckSpeciesAvailability())
    {
        gameOver = true;
        return;
    }

    // Check the winning condition.
    if (months >= WINNING_MONTH)
    {
        if (totalDeaths == 0)
        {
            cout << "\nCONGRATULATIONS!\n";
            cout << "You survived 36 months with all "
                << "animals intact!\n";
        }
        else
        {
            cout << "\nGAME OVER!\n";
            cout << "You reached 36 months, but not all "
                << "animals survived.\n";
        }

        gameOver = true;
    }
}

// --------------------------------------------------
// SAVE GAME
// --------------------------------------------------

void SaveGame()
{
    ofstream outFile("ark_save.txt");

    if (!outFile)
    {
        cout << "Unable to save the game.\n";
        return;
    }

    outFile << months << '\n';
    outFile << feedStock << '\n';
    outFile << totalDeaths << '\n';
    outFile << Ark.size() << '\n';

    for (const auto& animal : Ark)
    {
        outFile
            << quoted(animal->getCategory()) << ' '
            << quoted(animal->getSpecies()) << ' '
            << quoted(animal->getGender()) << ' '
            << animal->getAge() << ' '
            << animal->getReproductionTimer()
            << '\n';
    }

    outFile.close();

    cout << "\nGame saved successfully!\n";
}

// --------------------------------------------------
// LOAD GAME
// --------------------------------------------------

void LoadGame()
{
    ifstream inFile("ark_save.txt");

    if (!inFile)
    {
        cout << "No saved game was found.\n";
        return;
    }

    int savedMonths;
    int savedFeed;
    int savedDeaths;
    int savedSize;

    if (!(inFile >> savedMonths
        >> savedFeed
        >> savedDeaths
        >> savedSize))
    {
        cout << "The save file is invalid.\n";
        return;
    }

    if (savedMonths < 0 ||
        savedFeed < 0 ||
        savedDeaths < 0 ||
        savedSize < 0 ||
        savedSize > MAX_ANIMALS)
    {
        cout << "The save file contains invalid values.\n";
        return;
    }

    vector<unique_ptr<Animal>> loadedArk;

    for (int i = 0; i < savedSize; i++)
    {
        string category;
        string species;
        string gender;

        int age;
        int timer;

        if (!(inFile >> quoted(category)
            >> quoted(species)
            >> quoted(gender)
            >> age
            >> timer))
        {
            cout << "The save file is incomplete.\n";
            return;
        }

        if ((gender != "Male" && gender != "Female") ||
            age < 0 || timer < 0)
        {
            cout << "The save file contains invalid animal data.\n";
            return;
        }

        unique_ptr<Animal> animal =
            CreateAnimal(category, species, gender, age, timer);

        if (!animal)
        {
            cout << "The save file contains an unknown animal type.\n";
            return;
        }

        loadedArk.push_back(move(animal));
    }

    // Only replace the current game after the file is read.
    Ark = move(loadedArk);

    months = savedMonths;
    feedStock = savedFeed;
    totalDeaths = savedDeaths;

    gameOver = false;

    cout << "\nGame loaded successfully!\n";

    // Check whether the loaded game is already lost or won.
    if (!CheckSpeciesAvailability())
    {
        gameOver = true;
    }
    else if (months >= WINNING_MONTH)
    {
        gameOver = true;

        if (totalDeaths == 0)
        {
            cout << "You have already won this game!\n";
        }
        else
        {
            cout << "This saved game has already reached "
                << "the 36-month limit without all animals intact.\n";
        }
    }
}

// --------------------------------------------------
// MAIN PROGRAM
// --------------------------------------------------

int main()
{
    InitializeArk();

    int choice;

    while (!gameOver)
    {
        cout << "\n===================================\n";

        cout << "NOAH'S ARK INVENTORY APPLICATION\n";

        cout << "You have been on the Ark for "
            << months << " months.\n";

        cout << "Animals: " << Ark.size()
            << " / " << MAX_ANIMALS << '\n';

        cout << "Feed: " << feedStock << '\n';

        cout << "Total deaths: " << totalDeaths << '\n';

        cout << "\nWhat would you like to do?\n";

        cout << "1 - Let another month pass\n";
        cout << "2 - Check inventory\n";
        cout << "3 - Quit\n";
        cout << "4 - Play guessing game\n";
        cout << "5 - Save game\n";
        cout << "6 - Load game\n";

        cout << "Enter your choice: ";
        cin >> choice;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Please enter a valid menu number.\n";
            continue;
        }

        switch (choice)
        {
        case 1:
            AdvanceMonth();
            break;

        case 2:
            DisplayInventory();
            break;

        case 3:
            cout << "Thanks for playing!\n";
            gameOver = true;
            break;

        case 4:
            PlayGuessingGame();
            break;

        case 5:
            SaveGame();
            break;

        case 6:
            LoadGame();
            break;

        default:
            cout << "Invalid selection. Try again.\n";
        }
    }

    cout << "\nFinal Statistics\n";
    cout << "Months survived: " << months << '\n';
    cout << "Animals remaining: " << Ark.size() << '\n';
    cout << "Total deaths: " << totalDeaths << '\n';
    cout << "Remaining feed: " << feedStock << '\n';

    return 0;
}

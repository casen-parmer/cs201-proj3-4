/*
Shelbe Yousey, Casen Parmer, Riley Herchert - Dr. Don Yessick - Lucas Hasting
Implements random generation and loading of patients and doctors into Simulation.
*/

#include "datacontroller.h"

#include <exception>
#include <fstream>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <vector>

namespace dataController
{
    std::mt19937 rng(std::random_device{}());

    // https://www.ssa.gov/oact/babynames/decades/century.html
    const std::vector<std::string> names = {
        // male
        "James",
        "Michael",
        "John",
        "Robert",
        "David",
        "William",
        "Richard",
        "Joseph",
        "Thomas",
        "Christopher",
        "Charles",
        "Daniel",
        "Matthew",
        "Anthony",
        "Mark",
        "Steven",
        "Andrew",
        "Donald",
        "Joshua",
        "Paul",
        "Kevin",
        "Kenneth",
        "Brian",
        "Timothy",
        "Ronald",
        "Jason",
        "George",
        "Edward",
        "Jeffrey",
        "Jacob",
        "Ryan",
        "Nicholas",
        "Gary",
        "Eric",
        "Jonathan",
        "Stephen",
        "Larry",
        "Justin",
        "Benjamin",
        "Scott",
        "Brandon",
        "Samuel",
        "Alexander",
        "Gregory",
        "Patrick",
        "Jack",
        "Frank",
        "Raymond",
        "Dennis",
        "Aaron",
        "Tyler",
        "Jerry",
        "Jose",
        "Nathan",
        "Adam",
        "Henry",
        "Zachary",
        "Douglas",
        "Peter",
        "Noah",
        "Ethan",
        "Kyle",
        "Christian",
        "Jeremy",
        "Austin",
        "Keith",
        "Sean",
        "Terry",
        "Roger",
        "Dylan",
        "Walter",
        "Gerald",
        "Jordan",
        "Gabriel",
        "Carl",
        "Bryan",
        "Jesse",
        "Logan",
        "Lawrence",
        "Elijah",
        "Arthur",
        "Bruce",
        "Harold",
        "Billy",
        "Liam",
        "Alan",
        "Juan",
        "Joe",
        "Mason",
        "Lucas",
        "Randy",
        "Willie",
        "Wayne",
        "Vincent",
        "Caleb",
        "Albert",
        "Luke",
        "Isaac",
        "Bradley",
        "Cameron",
        // female
        "Mary",
        "Patricia",
        "Jennifer",
        "Linda",
        "Elizabeth",
        "Barbara",
        "Susan",
        "Jessica",
        "Karen",
        "Sarah",
        "Lisa",
        "Nancy",
        "Sandra",
        "Ashley",
        "Emily",
        "Kimberly",
        "Michelle",
        "Donna",
        "Margaret",
        "Carol",
        "Betty",
        "Amanda",
        "Melissa",
        "Deborah",
        "Stephanie",
        "Rebecca",
        "Sharon",
        "Cynthia",
        "Laura",
        "Amy",
        "Kathleen",
        "Angela",
        "Emma",
        "Shirley",
        "Dorothy",
        "Brenda",
        "Nicole",
        "Pamela",
        "Samantha",
        "Anna",
        "Olivia",
        "Katherine",
        "Christine",
        "Debra",
        "Rachel",
        "Maria",
        "Carolyn",
        "Janet",
        "Heather",
        "Diane",
        "Julie",
        "Catherine",
        "Victoria",
        "Joyce",
        "Lauren",
        "Kelly",
        "Christina",
        "Helen",
        "Joan",
        "Hannah",
        "Judith",
        "Andrea",
        "Evelyn",
        "Megan",
        "Cheryl",
        "Ruth",
        "Virginia",
        "Sophia",
        "Madison",
        "Jacqueline",
        "Abigail",
        "Isabella",
        "Teresa",
        "Sara",
        "Charlotte",
        "Janice",
        "Kathryn",
        "Martha",
        "Gloria",
        "Ann",
        "Judy",
        "Amber",
        "Danielle",
        "Denise",
        "Grace",
        "Julia",
        "Natalie",
        "Diana",
        "Marilyn",
        "Brittany",
        "Beverly",
        "Alice",
        "Theresa",
        "Jean",
        "Kayla",
        "Alexis",
        "Frances",
        "Ava",
        "Tiffany",
        "Lori",
    };

    // Generates a uniform random integer in [low, high]. Input: low, high bounds. Output: random integer.
    int randomInt(int low, int high)
    {
        return std::uniform_int_distribution<int>(low, high)(rng);
    }
    // Picks a random first name from the names list. Input: N/A. Output: name string.
    std::string randomName()
    {
        return names[randomInt(0, static_cast<int>(names.size()) - 1)];
    }
    // Builds a YYYY-MM-DD birthdate consistent with age. Input: age in years. Output: birthdate string.
    std::string randomBirthdate(int age)
    {
        int year = 2025 - age;
        int month = randomInt(1, 12);
        int day = randomInt(1, 28);
        return std::to_string(year) + "-" + (month < 10 ? "0" : "") + std::to_string(month) + "-" +
               (day < 10 ? "0" : "") + std::to_string(day);
    }
    // Parses one csv row and adds the person to sim. Input: sim, csv line. Output: true if a person was read, false otherwise
    bool loadRow(Simulation &sim, const std::string &line)
    {
        std::stringstream ss(line);
        std::string name, age, birthdate, role, skill, available, startTime, endTime, condition, arrivalTime, hired;
        std::getline(ss, name, ',');
        std::getline(ss, age, ',');
        std::getline(ss, birthdate, ',');
        std::getline(ss, role, ',');
        std::getline(ss, skill, ',');
        std::getline(ss, available, ',');
        std::getline(ss, startTime, ',');
        std::getline(ss, endTime, ',');
        std::getline(ss, condition, ',');
        std::getline(ss, arrivalTime, ',');
        std::getline(ss, hired, ',');
        try
        {
            // fields differ -> we must
            if (role == "doctor")
            {
                Doctor d(name, std::stoi(age), birthdate, std::stoi(skill), available == "1",
                         std::stoi(startTime), std::stoi(endTime));
                d.setHired(hired != "0"); // reset hiring
                sim.addPerson(d);
                return true;
            }
            if (role == "patient")
            {
                sim.addPerson(Patient(name, std::stoi(age), birthdate, std::stoi(condition), std::stoi(arrivalTime)));
                return true;
            }
        }
        catch (const std::exception &)
        {
            // stoi failed on a blank or non-numeric field, fall through
        }
        std::cout << "Skipping bad row: " << line << "\n";
        return false;
    }

    // Populates sim from btree.csv if it has any people, otherwise generates them. Input: sim, counts. Output: N/A.
    void loadData(Simulation &sim, int numPatients, int numDoctors)
    {
        std::ifstream input("output/btree.csv");
        std::string line;
        bool loaded = false;
        std::getline(input, line); // skip header
        while (std::getline(input, line))
        {
            if (loadRow(sim, line))
            {
                loaded = true;
            }
        }
        if (loaded)
        {
            return;
        }
        for (int i = 0; i < numPatients; i++)
        {
            sim.addPerson(generatePatient());
        }
        for (int i = 0; i < numDoctors; i++)
        {
            sim.addPerson(generateDoctor());
        }
    }

    // Writes every record in the b-tree to btree.csv. Input: simulation. Output: btree.csv file.
    void unloadData(Simulation &sim)
    {
        std::ofstream output("output/btree.csv");
        if (!output.is_open())
        {
            std::cerr << "Error opening file for writing!\n";
            return;
        }
        output << "name,age,birthdate,role,skill,available,startTime,endTime,condition,arrivalTime,hired\n";
        for (Person *person : sim.getRecords())
        {
            output << person->getName() << "," << person->getAge() << "," << person->getBirthdate() << ",";
            if (Doctor *d = dynamic_cast<Doctor *>(person))
            {
                output << "doctor," << d->getSkill() << "," << d->isAvailable() << ","
                       << d->getStartTime() << "," << d->getEndTime() << ",,," << d->isHired() << "\n";
            }
            else if (Patient *p = dynamic_cast<Patient *>(person))
            {
                output << "patient,,,,," << p->getCondition() << "," << p->getArrivalTime() << ",\n";
            }
        }
    }

    // Generates a random scheduled Patient. Input: N/A. Output: constructed Patient.
    Patient generatePatient()
    {
        int age = randomInt(1, 90);
        return Patient(randomName(), age, randomBirthdate(age), randomInt(1, 9), randomInt(480, 780));
    }

    // Generates a random Doctor with shift bounds. Input: N/A. Output: constructed Doctor.
    Doctor generateDoctor()
    {
        int age = randomInt(28, 70);
        int start = randomInt(480, 600);
        return Doctor("Dr. " + randomName(), age, randomBirthdate(age), randomInt(1, 10), true, start, start + randomInt(60, 240));
    }
}

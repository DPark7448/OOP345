#include <iostream>
#include <iomanip>
#include <fstream>
#include "Utilities.h"
#include "Utilities.h"
#include "College.h"
#include "College.h"
#include <limits>

int cout = 0; // won't compile if headers don't follow convention regarding namespaces

void loadData(const char* filename, seneca::College& theCollege)
{
	std::ifstream file(filename);
	if (!file)
	{
		std::cout << "ERROR: Cannot open file [" << filename << "].\n";
		return;
	}
	seneca::Person* thePerson = nullptr;
	while (file)
	{
		try
		{
			thePerson = seneca::buildInstance(file); // This is the correct use of thePerson.
			if (thePerson)
			{
				theCollege += thePerson; // This uses thePerson, so the warning shouldn't appear if this line is executed.
			}
			else
			{
				break; // or continue based on your logic for handling nullptr returns
			}
		}
		catch (const std::invalid_argument& e)
		{
			std::cerr << e.what() << std::endl;
			file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		}

		thePerson = seneca::buildInstance(file);
		if (thePerson)
			theCollege += thePerson;
	}
}



int main(int argc, char** argv)
{
	std::cout << "Command Line:\n";
	std::cout << "--------------------------\n";
	for (int i = 0; i < argc; i++)
		std::cout << std::setw(3) << i + 1 << ": " << argv[i] << '\n';
	std::cout << "--------------------------\n\n";

	seneca::College theCollege;
	::loadData(argv[1], theCollege);
	theCollege.display(std::cout);

	std::list<const seneca::Person*> persons;
	{
		auto isStudent = [](const seneca::Person* person) -> bool {
			return person->status() == "Student";
		};
		theCollege.select(isStudent, persons);

		std::cout << "|                                        Test #3 Students in the college!                                              |\n";
		std::cout << "------------------------------------------------------------------------------------------------------------------------\n";
		for (auto it = persons.begin(); it != persons.end(); ++it)
		{
			(*it)->display(std::cout);
			std::cout << std::endl;
		}
		std::cout << "------------------------------------------------------------------------------------------------------------------------\n";
	}

	persons.clear();
	{
		auto isProfessor = [](const seneca::Person* person) -> bool {
			return person->status() == "Professor";
		};
		theCollege.select(isProfessor, persons);

		std::cout << "|                                        Test #4 Professors in the college!                                            |\n";
		std::cout << "------------------------------------------------------------------------------------------------------------------------\n";
		for (const auto person : persons)
		{
			person->display(std::cout);
			std::cout << std::endl;
		}
		std::cout << "------------------------------------------------------------------------------------------------------------------------\n";
	}

	return cout;
}
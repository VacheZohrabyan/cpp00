#include "main.hpp"

int messages(std::string message)
{
	if (!message.compare("first name") || !message.compare("last name") || !message.compare("nick name"))
		return 0;
	else if (message == "phone number")
		return 1;
	else
		return 2;
	return 3;
}

std::string get_user_input(std::string message)
{
	std::string user_input;
	std::cout << "Enter " << message << ": ";
	while (user_input.length() == 0)
	{
		if (!std::getline(std::cin, user_input))
		{
			if (std::cin.eof())
				exit(0);
		}
		std::string::size_type i = 0;
		while (i < user_input.length())
		{
			if (messages(message) == 0 && !isalpha(user_input[i]))
			{
				user_input.clear();
				break;
			}
			else if (messages(message) == 1 && !isdigit(user_input[i]))
			{
				user_input.clear();
				break;
			}
			++i;
		}
		if (i == user_input.length() && user_input.length() != 0)
			break;
		else
			std::cout << "Enter correct " << message << ": ";
	}
	return user_input;
}

void add_user_in_contact(PhoneBook* phoneBook)
{
	std::string first_name;
	std::string last_name;
	std::string nick_name;
	std::string phone_number;
	std::string darkest_secret;

	first_name = get_user_input("first name");
	last_name = get_user_input("last name");
	nick_name = get_user_input("nick name");
	phone_number = get_user_input("phone number");
	darkest_secret = get_user_input("darkest secret");

	Contact contact(first_name, last_name, nick_name, phone_number, darkest_secret);
	phoneBook->Add(contact);
}

int main()
{
	std::string value;
	PhoneBook phoneBook;
	while (1)
	{
		std::cout << "Enter ADD to add, SEARCH to search, EXIT to exit" << std::endl;
		if (!std::getline(std::cin, value))
		{
			if (std::cin.eof())
				return (0);
		}
		if (value == "ADD")
			add_user_in_contact(&phoneBook);
		else if (value == "SEARCH")
			phoneBook.Search();
		else if (value == "EXIT")
			return 0;
		else
			continue;
	}
}
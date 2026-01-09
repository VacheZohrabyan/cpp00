#include "PhoneBook.hpp"
#include <cstdlib>

PhoneBook::PhoneBook()
{
	contact_size = 0;
}

PhoneBook::~PhoneBook()
{

}

void PhoneBook::Add(Contact contact)
{
	if (contact_size == 8)
	{
		int i = 0;
		for (; i < contact_size - 1; ++i)
		{
			contact_array[i] = contact_array[i + 1];
		}
		contact_array[i] = contact;
	}
	else
	{
		contact_array[contact_size] = contact;
		++contact_size;
	}
}

int PhoneBook::get_contact_size()
{
	return contact_size;
}

void print_text(std::string value)
{
	if (value.length() > 10)
	{
		value.resize(9);
		value.append(".");
		std::cout << value << "|";
	}
	else
	{
		std::cout << std::setfill(' ') << std::setw(10) << value;
		std::cout << "|";
	}
}

void print_colum(Contact* contact, int size)
{
	int i = 0;
	while (i < size)
	{
		std::cout << std::setfill(' ') << std::setw(10) << (i + 1) << "|";
		print_text(contact[i].get_first_name());
		print_text(contact[i].get_last_name());
		print_text(contact[i].get_nick_name());
		std::cout << std::endl;
		++i;
	}
	std::cout << std::endl;
}

void print_colum_name()
{
	print_text("index");
	print_text("first name");
	print_text("last name");
	print_text("nick name");
	std::cout << std::endl;
}

void print_contact(Contact contact)
{
	std::cout << contact.get_first_name() << "|";
	std::cout << contact.get_last_name() << "|";
	std::cout << contact.get_nick_name() << "|";
	std::cout << contact.get_phone_number() << "|";
	std::cout << contact.get_darkest_secret();
	std::cout << std::endl;
}

void PhoneBook::Search()
{
	int index;
	print_colum_name();
	print_colum(contact_array, get_contact_size());
	std::cout << "Enter index: ";
	if (!(std::cin >> index))
	{
		if (std::cin.eof())
			exit(0);
		std::cout << "Invalid index: \n";
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		return ;
	}
	else if (index > 0 && index <= get_contact_size())
		print_contact(contact_array[index - 1]);
	else
		std::cout << "Invalid argument\n";
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}
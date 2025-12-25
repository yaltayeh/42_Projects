/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaltayeh <yaltayeh@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 07:53:25 by yaltayeh          #+#    #+#             */
/*   Updated: 2025/11/04 09:02:07 by yaltayeh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"
#include "Intern.hpp"
#include <iostream>
#include <vector>
#include <sstream>
#include <cstdlib>

void	printHelp()
{
	std::cout << "\n" << BOLD << CYAN << "========== BUREAUCRAT & FORM MANAGEMENT SYSTEM ==========" << RESET << std::endl;
	std::cout << BOLD << "Bureaucrat Commands:" << RESET << std::endl;
	std::cout << "  " << GREEN << "employment" << RESET << " <name> <grade>     - Create new employee" << std::endl;
	std::cout << "  " << GREEN << "emp" << RESET << " <name> <grade>            - Shorthand for employment" << std::endl;
	std::cout << "  " << GREEN << "list" << RESET << "                          - Display all employees" << std::endl;
	std::cout << "  " << GREEN << "promote" << RESET << " <id>                  - Promote employee by ID" << std::endl;
	std::cout << "  " << GREEN << "demote" << RESET << " <id>                   - Demote employee by ID" << std::endl;
	std::cout << "  " << GREEN << "dismissal" << RESET << " <id>                - Fire employee by ID" << std::endl;
	std::cout << "  " << GREEN << "dis" << RESET << " <id>                      - Shorthand for dismissal" << std::endl;
	std::cout << "\n" << BOLD << "Form Commands:" << RESET << std::endl;
	std::cout << "  " << GREEN << "shrubbery" << RESET << " <target>           - Create ShrubberyCreationForm" << std::endl;
	std::cout << "  " << GREEN << "robotomy" << RESET << " <target>            - Create RobotomyRequestForm" << std::endl;
	std::cout << "  " << GREEN << "pardon" << RESET << " <target>              - Create PresidentialPardonForm" << std::endl;
	std::cout << "  " << GREEN << "forms" << RESET << "                        - List all forms" << std::endl;
	std::cout << "  " << GREEN << "sign" << RESET << " <empID> <formID>        - Sign form with employee" << std::endl;
	std::cout << "  " << GREEN << "exec" << RESET << " <empID> <formID>        - Execute form with employee" << std::endl;
	std::cout << "  " << GREEN << "destroy" << RESET << " <formID>             - Destroy a form" << std::endl;
	std::cout << "\n" << BOLD << "Intern Commands:" << RESET << std::endl;
	std::cout << "  " << GREEN << "intern" << RESET << "                       - Create a new intern" << std::endl;
	std::cout << "  " << GREEN << "interns" << RESET << "                      - List all interns" << std::endl;
	std::cout << "  " << GREEN << "fire-intern" << RESET << " <id>             - Fire an intern by ID" << std::endl;
	std::cout << "  " << GREEN << "make-form" << RESET << " <internID> <type> <target> - Make form using intern" << std::endl;
	std::cout << "    " << CYAN << "Form types:" << RESET << " shrubbery creation, robotomy request, presidential pardon" << std::endl;
	std::cout << "\n" << BOLD << "General:" << RESET << std::endl;
	std::cout << "  " << GREEN << "help" << RESET << "                          - Display this help message" << std::endl;
	std::cout << "  " << GREEN << "exit" << RESET << " (or " << GREEN << "quit" << RESET << ", " << GREEN << "q" << RESET << ", " << GREEN << "Ctrl-D" << RESET << ") - Exit the program" << std::endl;
	std::cout << BOLD << CYAN << "============================================================" << RESET << std::endl;
}

void	listEmployees(const std::vector<Bureaucrat*>& employees)
{
	if (employees.empty())
	{
		std::cout << YELLOW << "No employees in the system." << RESET << std::endl;
		return;
	}
	
	std::cout << "\n" << BOLD << BLUE << "========== EMPLOYEE LIST ==========" << RESET << std::endl;
	for (size_t i = 0; i < employees.size(); i++)
	{
		std::cout << CYAN << "[" << i << "]" << RESET << " " << *employees[i] << std::endl;
	}
	std::cout << BOLD << BLUE << "====================================" << RESET << std::endl;
}

void	createEmployee(std::vector<Bureaucrat*>& employees, const std::string& name, int grade)
{
	try
	{
		Bureaucrat* newEmployee = new Bureaucrat(name, grade);
		employees.push_back(newEmployee);
		std::cout << GREEN << "✓ Employee created successfully!" << RESET << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << RED << "✗ Error: " << e.what() << RESET << std::endl;
	}
}

void	promoteEmployee(std::vector<Bureaucrat*>& employees, size_t id)
{
	if (employees.empty())
	{
		std::cout << YELLOW << "No employees to promote." << RESET << std::endl;
		return;
	}

	if (id >= employees.size())
	{
		std::cout << RED << "✗ Error: Invalid employee ID." << RESET << std::endl;
		return;
	}

	try
	{
		employees[id]->promotion();
	}
	catch (std::exception& e)
	{
		std::cout << RED << "✗ Error: " << e.what() << RESET << std::endl;
	}
}

void	demoteEmployee(std::vector<Bureaucrat*>& employees, size_t id)
{
	if (employees.empty())
	{
		std::cout << YELLOW << "No employees to demote." << RESET << std::endl;
		return;
	}

	if (id >= employees.size())
	{
		std::cout << RED << "✗ Error: Invalid employee ID." << RESET << std::endl;
		return;
	}

	try
	{
		employees[id]->demoted();
	}
	catch (std::exception& e)
	{
		std::cout << RED << "✗ Error: " << e.what() << RESET << std::endl;
	}
}

void	dismissEmployee(std::vector<Bureaucrat*>& employees, size_t id)
{
	if (employees.empty())
	{
		std::cout << YELLOW << "No employees to dismiss." << RESET << std::endl;
		return;
	}

	if (id >= employees.size())
	{
		std::cout << RED << "✗ Error: Invalid employee ID." << RESET << std::endl;
		return;
	}

	delete employees[id];
	employees.erase(employees.begin() + id);
	std::cout << GREEN << "✓ Employee dismissed successfully!" << RESET << std::endl;
}

void	listForms(const std::vector<AForm*>& forms)
{
	if (forms.empty())
	{
		std::cout << YELLOW << "No forms in the system." << RESET << std::endl;
		return;
	}
	
	std::cout << "\n" << BOLD << MAGENTA << "========== FORM LIST ==========" << RESET << std::endl;
	for (size_t i = 0; i < forms.size(); i++)
	{
		std::cout << CYAN << "[" << i << "]" << RESET << " " << forms[i]->getName() 
				  << " | Signed: " << (forms[i]->getIsSigned() ? GREEN "Yes" RESET : RED "No" RESET)
				  << " | Sign Grade: " << forms[i]->getGradeToSign()
				  << " | Exec Grade: " << forms[i]->getGradeToExecute() << std::endl;
	}
	std::cout << BOLD << MAGENTA << "===============================" << RESET << std::endl;
}

void	createShrubberyForm(std::vector<AForm*>& forms, const std::string& target)
{
	try
	{
		AForm* newForm = new ShrubberyCreationForm(target);
		forms.push_back(newForm);
		std::cout << GREEN << "✓ ShrubberyCreationForm for '" << target << "' created!" << RESET << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << RED << "✗ Error: " << e.what() << RESET << std::endl;
	}
}

void	createRobotomyForm(std::vector<AForm*>& forms, const std::string& target)
{
	try
	{
		AForm* newForm = new RobotomyRequestForm(target);
		forms.push_back(newForm);
		std::cout << GREEN << "✓ RobotomyRequestForm for '" << target << "' created!" << RESET << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << RED << "✗ Error: " << e.what() << RESET << std::endl;
	}
}

void	createPardonForm(std::vector<AForm*>& forms, const std::string& target)
{
	try
	{
		AForm* newForm = new PresidentialPardonForm(target);
		forms.push_back(newForm);
		std::cout << GREEN << "✓ PresidentialPardonForm for '" << target << "' created!" << RESET << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << RED << "✗ Error: " << e.what() << RESET << std::endl;
	}
}

void	signForm(std::vector<Bureaucrat*>& employees, std::vector<AForm*>& forms, size_t empID, size_t formID)
{
	if (employees.empty())
	{
		std::cout << YELLOW << "No employees in the system." << RESET << std::endl;
		return;
	}

	if (forms.empty())
	{
		std::cout << YELLOW << "No forms in the system." << RESET << std::endl;
		return;
	}

	if (empID >= employees.size())
	{
		std::cout << RED << "✗ Error: Invalid employee ID." << RESET << std::endl;
		return;
	}

	if (formID >= forms.size())
	{
		std::cout << RED << "✗ Error: Invalid form ID." << RESET << std::endl;
		return;
	}

	employees[empID]->signForm(*forms[formID]);
}

void	executeForm(std::vector<Bureaucrat*>& employees, std::vector<AForm*>& forms, size_t empID, size_t formID)
{
	if (employees.empty())
	{
		std::cout << YELLOW << "No employees in the system." << RESET << std::endl;
		return;
	}

	if (forms.empty())
	{
		std::cout << YELLOW << "No forms in the system." << RESET << std::endl;
		return;
	}

	if (empID >= employees.size())
	{
		std::cout << RED << "✗ Error: Invalid employee ID." << RESET << std::endl;
		return;
	}

	if (formID >= forms.size())
	{
		std::cout << RED << "✗ Error: Invalid form ID." << RESET << std::endl;
		return;
	}

	try
	{
		forms[formID]->execute(*employees[empID]);
		std::cout << GREEN << "✓ Form '" << forms[formID]->getName() 
				  << "' executed by " << employees[empID]->getName() << RESET << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << RED << "✗ Error: " << e.what() << RESET << std::endl;
	}
}

void	destroyForm(std::vector<AForm*>& forms, size_t id)
{
	if (forms.empty())
	{
		std::cout << YELLOW << "No forms to destroy." << RESET << std::endl;
		return;
	}

	if (id >= forms.size())
	{
		std::cout << RED << "✗ Error: Invalid form ID." << RESET << std::endl;
		return;
	}

	std::string formName = forms[id]->getName();
	delete forms[id];
	forms.erase(forms.begin() + id);
	std::cout << GREEN << "✓ Form '" << formName << "' destroyed successfully!" << RESET << std::endl;
}

void	createIntern(std::vector<Intern*>& interns)
{
	try
	{
		Intern* newIntern = new Intern();
		interns.push_back(newIntern);
		std::cout << GREEN << "✓ New intern hired! ID: " << (interns.size() - 1) << RESET << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << RED << "✗ Error: " << e.what() << RESET << std::endl;
	}
}

void	listInterns(const std::vector<Intern*>& interns)
{
	if (interns.empty())
	{
		std::cout << YELLOW << "No interns in the system." << RESET << std::endl;
		return;
	}
	
	std::cout << "\n" << BOLD << GREEN << "========== INTERN LIST ==========" << RESET << std::endl;
	for (size_t i = 0; i < interns.size(); i++)
	{
		std::cout << CYAN << "[" << i << "]" << RESET << " Intern #" << i << std::endl;
	}
	std::cout << BOLD << GREEN << "==================================" << RESET << std::endl;
}

void	fireIntern(std::vector<Intern*>& interns, size_t id)
{
	if (interns.empty())
	{
		std::cout << YELLOW << "No interns to fire." << RESET << std::endl;
		return;
	}

	if (id >= interns.size())
	{
		std::cout << RED << "✗ Error: Invalid intern ID." << RESET << std::endl;
		return;
	}

	delete interns[id];
	interns.erase(interns.begin() + id);
	std::cout << GREEN << "✓ Intern fired successfully!" << RESET << std::endl;
}

void	makeFormWithIntern(std::vector<Intern*>& interns, std::vector<AForm*>& forms, size_t internID, const std::string& formType, const std::string& target)
{
	if (interns.empty())
	{
		std::cout << YELLOW << "No interns in the system." << RESET << std::endl;
		return;
	}

	if (internID >= interns.size())
	{
		std::cout << RED << "✗ Error: Invalid intern ID." << RESET << std::endl;
		return;
	}

	try
	{
		AForm* newForm = interns[internID]->makeForm(formType, target);
		forms.push_back(newForm);
		std::cout << GREEN << "✓ Intern #" << internID << " successfully created " << formType << " form for '" << target << "'!" << RESET << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << RED << "✗ Error: " << e.what() << RESET << std::endl;
	}
}

int main()
{
	std::vector<Bureaucrat*> employees;
	std::vector<AForm*> forms;
	std::vector<Intern*> interns;
	std::string line;
	std::string command;

	srand(time(0));

	std::cout << BOLD << BLUE << "Welcome to the Bureaucrat & Form Management System!" << RESET << std::endl;
	
	// Create demo data
	std::cout << YELLOW << "\n📦 Loading demo data..." << RESET << std::endl;
	try
	{
		// Create demo employees
		employees.push_back(new Bureaucrat("Alice", 1));
		employees.push_back(new Bureaucrat("Bob", 50));
		employees.push_back(new Bureaucrat("Charlie", 140));
		
		// Create demo forms
		forms.push_back(new ShrubberyCreationForm("Garden"));
		forms.push_back(new RobotomyRequestForm("Bender"));
		forms.push_back(new PresidentialPardonForm("Arthur"));
		
		// Create demo interns
		interns.push_back(new Intern());
		interns.push_back(new Intern());
		
		std::cout << GREEN << "✓ Demo data loaded: 3 employees, 3 forms, and 2 interns created!" << RESET << std::endl;
		std::cout << YELLOW << "💡 Tip: Try 'list' to see employees, 'forms' to see forms, 'interns' to see interns, or 'help' for all commands." << RESET << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << RED << "✗ Error loading demo data: " << e.what() << RESET << std::endl;
	}
	
	std::cout << "\nType '" << GREEN << "help" << RESET << "' for available commands." << std::endl;

	while (true)
	{
		std::cout << "\n" << BOLD << "> " << RESET;
		std::cout.flush();
		
		if (!std::getline(std::cin, line))
		{
			if (std::cin.eof())
			{
				std::cout << "\n" << YELLOW << "EOF detected. Cleaning up and exiting..." << RESET << std::endl;
				for (size_t i = 0; i < employees.size(); i++)
					delete employees[i];
				employees.clear();
				for (size_t i = 0; i < forms.size(); i++)
					delete forms[i];
				forms.clear();
				for (size_t i = 0; i < interns.size(); i++)
					delete interns[i];
				interns.clear();
				std::cout << BOLD << GREEN << "Goodbye!" << RESET << std::endl;
				return 0;
			}
			std::cin.clear();
			continue;
		}

		// Filter out ANSI escape sequences (arrow keys, etc.)
		if (!line.empty() && line[0] == 27)
		{
			// Skip escape sequences (arrow keys produce ESC[A, ESC[B, ESC[C, ESC[D)
			continue;
		}

		std::istringstream iss(line);
		iss >> command;

		if (command == "help")
		{
			printHelp();
		}
		else if (command == "employment" || command == "emp")
		{
			std::string name;
			int grade;
			
			if (!(iss >> name >> grade))
			{
				std::cout << RED << "✗ Error: Usage: " << command << " <name> <grade>" << RESET << std::endl;
				continue;
			}
			
			createEmployee(employees, name, grade);
		}
		else if (command == "list")
		{
			listEmployees(employees);
		}
		else if (command == "promote")
		{
			size_t id;
			
			if (!(iss >> id))
			{
				std::cout << RED << "✗ Error: Usage: promote <id>" << RESET << std::endl;
				continue;
			}
			
			promoteEmployee(employees, id);
		}
		else if (command == "demote")
		{
			size_t id;
			
			if (!(iss >> id))
			{
				std::cout << RED << "✗ Error: Usage: demote <id>" << RESET << std::endl;
				continue;
			}
			
			demoteEmployee(employees, id);
		}
		else if (command == "dismissal" || command == "dis")
		{
			size_t id;
			
			if (!(iss >> id))
			{
				std::cout << RED << "✗ Error: Usage: " << command << " <id>" << RESET << std::endl;
				continue;
			}
			
			dismissEmployee(employees, id);
		}
		else if (command == "shrubbery")
		{
			std::string target;
			
			if (!(iss >> target))
			{
				std::cout << RED << "✗ Error: Usage: shrubbery <target>" << RESET << std::endl;
				continue;
			}
			
			createShrubberyForm(forms, target);
		}
		else if (command == "robotomy")
		{
			std::string target;
			
			if (!(iss >> target))
			{
				std::cout << RED << "✗ Error: Usage: robotomy <target>" << RESET << std::endl;
				continue;
			}
			
			createRobotomyForm(forms, target);
		}
		else if (command == "pardon")
		{
			std::string target;
			
			if (!(iss >> target))
			{
				std::cout << RED << "✗ Error: Usage: pardon <target>" << RESET << std::endl;
				continue;
			}
			
			createPardonForm(forms, target);
		}
		else if (command == "forms")
		{
			listForms(forms);
		}
		else if (command == "sign")
		{
			size_t empID, formID;
			
			if (!(iss >> empID >> formID))
			{
				std::cout << RED << "✗ Error: Usage: sign <employeeID> <formID>" << RESET << std::endl;
				continue;
			}
			
			signForm(employees, forms, empID, formID);
		}
		else if (command == "exec")
		{
			size_t empID, formID;
			
			if (!(iss >> empID >> formID))
			{
				std::cout << RED << "✗ Error: Usage: exec <employeeID> <formID>" << RESET << std::endl;
				continue;
			}
			
			executeForm(employees, forms, empID, formID);
		}
		else if (command == "destroy")
		{
			size_t id;
			
			if (!(iss >> id))
			{
				std::cout << RED << "✗ Error: Usage: destroy <formID>" << RESET << std::endl;
				continue;
			}
			
			destroyForm(forms, id);
		}
		else if (command == "intern")
		{
			createIntern(interns);
		}
		else if (command == "interns")
		{
			listInterns(interns);
		}
		else if (command == "fire-intern")
		{
			size_t id;
			
			if (!(iss >> id))
			{
				std::cout << RED << "✗ Error: Usage: fire-intern <internID>" << RESET << std::endl;
				continue;
			}
			
			fireIntern(interns, id);
		}
		else if (command == "make-form")
		{
			size_t internID;
			std::string formType, target;
			
			if (!(iss >> internID))
			{
				std::cout << RED << "✗ Error: Usage: make-form <internID> <formType> <target>" << RESET << std::endl;
				std::cout << CYAN << "Available form types: shrubbery creation, robotomy request, presidential pardon" << RESET << std::endl;
				continue;
			}
			
			// Read the rest of the line to handle multi-word form types
			std::string remaining;
			std::getline(iss, remaining);
			
			// Remove leading whitespace
			size_t start = remaining.find_first_not_of(" \t");
			if (start == std::string::npos)
			{
				std::cout << RED << "✗ Error: Usage: make-form <internID> <formType> <target>" << RESET << std::endl;
				std::cout << CYAN << "Available form types: shrubbery creation, robotomy request, presidential pardon" << RESET << std::endl;
				continue;
			}
			remaining = remaining.substr(start);
			
			// Find the last space to separate form type and target
			size_t lastSpace = remaining.find_last_of(' ');
			if (lastSpace == std::string::npos)
			{
				std::cout << RED << "✗ Error: Usage: make-form <internID> <formType> <target>" << RESET << std::endl;
				std::cout << CYAN << "Available form types: shrubbery creation, robotomy request, presidential pardon" << RESET << std::endl;
				continue;
			}
			
			formType = remaining.substr(0, lastSpace);
			target = remaining.substr(lastSpace + 1);
			
			makeFormWithIntern(interns, forms, internID, formType, target);
		}
		else if (command == "exit" || command == "quit" || command == "q")
		{
			std::cout << YELLOW << "Cleaning up and exiting..." << RESET << std::endl;
			for (size_t i = 0; i < employees.size(); i++)
				delete employees[i];
			employees.clear();
			for (size_t i = 0; i < forms.size(); i++)
				delete forms[i];
			forms.clear();
			for (size_t i = 0; i < interns.size(); i++)
				delete interns[i];
			interns.clear();
			std::cout << BOLD << GREEN << "Goodbye!" << RESET << std::endl;
			return 0;
		}
		else if (command.empty())
		{
			continue;
		}
		else
		{
			std::cout << RED << "✗ Unknown command: '" << command << "'. Type 'help' for available commands." << RESET << std::endl;
		}
	}

	// Cleanup in case of abnormal exit
	for (size_t i = 0; i < employees.size(); i++)
		delete employees[i];
	for (size_t i = 0; i < forms.size(); i++)
		delete forms[i];
	for (size_t i = 0; i < interns.size(); i++)
		delete interns[i];

	return 0;
}

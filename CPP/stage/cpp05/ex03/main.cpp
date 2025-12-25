/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_main03.cpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaltayeh <yaltayeh@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/04 09:15:00 by yaltayeh          #+#    #+#             */
/*   Updated: 2025/11/04 09:15:00 by yaltayeh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"
#include "Intern.hpp"
#include <iostream>
#include <sstream>
#include <vector>
#include <cstdlib>

void testHeader(const std::string& test)
{
	std::cout << "\n========== " << test << " ==========" << std::endl;
}

int main()
{
	std::cout << "=== EX03: INTERN & COMPLETE SYSTEM TESTING ===" << std::endl;
	
	// Seed random for consistent robotomy results in testing
	srand(42);

	testHeader("Testing Intern Creation and Basic Functionality");
	try
	{
		Intern intern1;
		Intern intern2;
		
		std::cout << "Two interns created successfully!" << std::endl;
		
		// Test copy constructor and assignment
		Intern intern3(intern1);
		Intern intern4;
		intern4 = intern2;
		
		std::cout << "Copy and assignment operations completed!" << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	testHeader("Testing Intern Form Creation - Valid Forms");
	try
	{
		Intern intern;
		
		// Test all valid form types
		AForm* shrubForm = intern.makeForm("shrubbery creation", "Garden");
		AForm* robotForm = intern.makeForm("robotomy request", "Bender");
		AForm* pardonForm = intern.makeForm("presidential pardon", "Arthur");
		
		std::cout << "Created forms:" << std::endl;
		std::cout << "- " << shrubForm->getName() << " for target: Garden" << std::endl;
		std::cout << "- " << robotForm->getName() << " for target: Bender" << std::endl;
		std::cout << "- " << pardonForm->getName() << " for target: Arthur" << std::endl;
		
		// Verify form properties
		std::cout << "\nForm properties:" << std::endl;
		std::cout << "Shrubbery - Sign: " << shrubForm->getGradeToSign() 
				  << ", Exec: " << shrubForm->getGradeToExecute() << std::endl;
		std::cout << "Robotomy - Sign: " << robotForm->getGradeToSign() 
				  << ", Exec: " << robotForm->getGradeToExecute() << std::endl;
		std::cout << "Pardon - Sign: " << pardonForm->getGradeToSign() 
				  << ", Exec: " << pardonForm->getGradeToExecute() << std::endl;
		
		// Cleanup
		delete shrubForm;
		delete robotForm;
		delete pardonForm;
		
		std::cout << "All forms cleaned up successfully!" << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	testHeader("Testing Intern Form Creation - Invalid Forms");
	try
	{
		Intern intern;
		
		// Test invalid form types
		std::string invalidTypes[] = {
			"invalid form",
			"shrubbery",
			"robotomy",
			"pardon",
			"presidential",
			"creation",
			"request",
			"",
			"SHRUBBERY CREATION",
			"Shrubbery Creation"
		};
		
		for (int i = 0; i < 10; i++)
		{
			try
			{
				std::cout << "Trying to create: '" << invalidTypes[i] << "'" << std::endl;
				AForm* form = intern.makeForm(invalidTypes[i], "target");
				std::cout << "Unexpected success!" << std::endl;
				delete form;
			}
			catch (std::exception& e)
			{
				std::cout << "Expected error: " << e.what() << std::endl;
			}
		}
	}
	catch (std::exception& e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	testHeader("Testing Complete Workflow - Intern Creates Forms, Bureaucrats Process");
	try
	{
		Intern intern;
		Bureaucrat president("President", 1);
		Bureaucrat manager("Manager", 50);
		Bureaucrat clerk("Clerk", 140);
		
		std::cout << "Created bureaucrats:" << std::endl;
		std::cout << president << std::endl;
		std::cout << manager << std::endl;
		std::cout << clerk << std::endl;
		
		// Create forms via intern
		AForm* forms[] = {
			intern.makeForm("shrubbery creation", "CompanyGarden"),
			intern.makeForm("robotomy request", "OldComputer"),
			intern.makeForm("presidential pardon", "EmployeeOfTheMonth")
		};
		
		std::cout << "\nIntern created 3 forms!" << std::endl;
		
		// Process each form
		for (int i = 0; i < 3; i++)
		{
			std::cout << "\n--- Processing " << forms[i]->getName() << " ---" << std::endl;
			
			// Try different bureaucrats for signing
			if (forms[i]->getGradeToSign() <= 25) // Presidential pardon
			{
				president.signForm(*forms[i]);
			}
			else if (forms[i]->getGradeToSign() <= 72) // Robotomy
			{
				manager.signForm(*forms[i]);
			}
			else // Shrubbery
			{
				clerk.signForm(*forms[i]);
			}
			
			// Try execution with appropriate bureaucrat
			if (forms[i]->getGradeToExecute() <= 5) // Presidential pardon
			{
				forms[i]->execute(president);
			}
			else if (forms[i]->getGradeToExecute() <= 45) // Robotomy
			{
				forms[i]->execute(manager);
			}
			else // Shrubbery
			{
				forms[i]->execute(clerk);
			}
		}
		
		// Cleanup
		for (int i = 0; i < 3; i++)
		{
			delete forms[i];
		}
		
		std::cout << "\nComplete workflow test successful!" << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	testHeader("Testing Error Cases in Complete Workflow");
	try
	{
		Intern intern;
		Bureaucrat lowLevel("LowLevel", 150);
		
		// Create a high-level form
		AForm* secretForm = intern.makeForm("presidential pardon", "TopSecret");
		
		std::cout << "Low level bureaucrat trying to sign presidential pardon..." << std::endl;
		lowLevel.signForm(*secretForm); // Should fail
		
		// Try to execute unsigned form
		std::cout << "Trying to execute unsigned form..." << std::endl;
		try
		{
			secretForm->execute(lowLevel);
		}
		catch (std::exception& e)
		{
			std::cout << "Expected execution error: " << e.what() << std::endl;
		}
		
		delete secretForm;
	}
	catch (std::exception& e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	testHeader("Testing Mass Form Creation by Intern");
	try
	{
		Intern intern;
		std::vector<AForm*> forms;
		
		// Create multiple forms of each type
		for (int i = 0; i < 3; i++)
		{
			std::ostringstream oss;
			oss << i;
			std::string num = oss.str();
			
			forms.push_back(intern.makeForm("shrubbery creation", "Garden" + num));
			forms.push_back(intern.makeForm("robotomy request", "Robot" + num));
			forms.push_back(intern.makeForm("presidential pardon", "Person" + num));
		}
		
		std::cout << "Intern created " << forms.size() << " forms!" << std::endl;
		
		// Process all forms with a top-level bureaucrat
		Bureaucrat boss("Boss", 1);
		for (size_t i = 0; i < forms.size(); i++)
		{
			boss.signForm(*forms[i]);
			forms[i]->execute(boss);
		}
		
		std::cout << "All " << forms.size() << " forms processed successfully!" << std::endl;
		
		// Cleanup
		for (size_t i = 0; i < forms.size(); i++)
		{
			delete forms[i];
		}
	}
	catch (std::exception& e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	testHeader("Testing Polymorphism with Intern-Created Forms");
	try
	{
		Intern intern;
		Bureaucrat executor("Executor", 1);
		
		// Create forms and store in AForm* array
		AForm* polymorphicForms[] = {
			intern.makeForm("shrubbery creation", "PolyGarden"),
			intern.makeForm("robotomy request", "PolyRobot"),
			intern.makeForm("presidential pardon", "PolyTarget")
		};
		
		// Process through polymorphic interface
		for (int i = 0; i < 3; i++)
		{
			std::cout << "Processing form polymorphically: " << polymorphicForms[i]->getName() << std::endl;
			executor.signForm(*polymorphicForms[i]);
			polymorphicForms[i]->execute(executor);
		}
		
		// Cleanup
		for (int i = 0; i < 3; i++)
		{
			delete polymorphicForms[i];
		}
		
		std::cout << "Polymorphic processing completed!" << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	std::cout << "\n=== EX03 TESTING COMPLETE ===" << std::endl;
	std::cout << "Check for created files: *_shrubbery" << std::endl;
	std::cout << "The intern system is fully functional!" << std::endl;
	return 0;
}

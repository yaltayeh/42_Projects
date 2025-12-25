/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_main02.cpp                                  :+:      :+:    :+:   */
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
#include <iostream>
#include <cstdlib>

void testHeader(const std::string& test)
{
	std::cout << "\n========== " << test << " ==========" << std::endl;
}

int main()
{
	std::cout << "=== EX02: AFORM & CONCRETE FORMS TESTING ===" << std::endl;
	
	// Seed random for consistent robotomy results in testing
	srand(42);

	testHeader("Testing ShrubberyCreationForm");
	try
	{
		ShrubberyCreationForm shrub1("Garden");
		ShrubberyCreationForm shrub2("Park");
		
		std::cout << "Form 1: " << shrub1.getName() << ", Sign: " << shrub1.getGradeToSign() 
				  << ", Exec: " << shrub1.getGradeToExecute() << std::endl;
		std::cout << "Form 2: " << shrub2.getName() << ", Sign: " << shrub2.getGradeToSign() 
				  << ", Exec: " << shrub2.getGradeToExecute() << std::endl;
		
		// Test target getter and setter
		std::cout << "Target 1: " << shrub1.getTarget() << std::endl;
		shrub1.setTarget("NewGarden");
		std::cout << "Updated Target 1: " << shrub1.getTarget() << std::endl;
		
		// Test execution without signing
		Bureaucrat worker("Worker", 100);
		try
		{
			shrub1.execute(worker); // Should fail - not signed
		}
		catch (std::exception& e)
		{
			std::cout << "Expected error (not signed): " << e.what() << std::endl;
		}
		
		// Test execution with insufficient grade
		worker.signForm(shrub1);
		try
		{
			shrub1.execute(worker); // Should fail - grade too low
		}
		catch (std::exception& e)
		{
			std::cout << "Expected error (grade too low): " << e.what() << std::endl;
		}
		
		// Test successful execution
		Bureaucrat supervisor("Supervisor", 130);
		supervisor.signForm(shrub2);
		shrub2.execute(supervisor); // Should succeed
		std::cout << "Shrubbery form executed successfully!" << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	testHeader("Testing RobotomyRequestForm");
	try
	{
		RobotomyRequestForm robot1("Bender");
		RobotomyRequestForm robot2("R2D2");
		
		std::cout << "Form 1: " << robot1.getName() << ", Sign: " << robot1.getGradeToSign() 
				  << ", Exec: " << robot1.getGradeToExecute() << std::endl;
		
		// Test target methods
		std::cout << "Target: " << robot1.getTarget() << std::endl;
		robot1.setTarget("C3PO");
		std::cout << "Updated Target: " << robot1.getTarget() << std::endl;
		
		// Test signing and execution
		Bureaucrat engineer("Engineer", 40);
		engineer.signForm(robot1);
		
		// Execute multiple times to see random success/failure
		std::cout << "Attempting robotomy executions:" << std::endl;
		for (int i = 0; i < 5; i++)
		{
			try
			{
				robot1.execute(engineer);
			}
			catch (std::exception& e)
			{
				std::cout << "Execution " << (i+1) << " error: " << e.what() << std::endl;
			}
		}
		
		// Test with insufficient execution grade
		Bureaucrat lowEngineer("LowEngineer", 50);
		lowEngineer.signForm(robot2);
		try
		{
			robot2.execute(lowEngineer); // Should fail
		}
		catch (std::exception& e)
		{
			std::cout << "Expected error (insufficient exec grade): " << e.what() << std::endl;
		}
	}
	catch (std::exception& e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	testHeader("Testing PresidentialPardonForm");
	try
	{
		PresidentialPardonForm pardon1("Arthur Dent");
		PresidentialPardonForm pardon2("Ford Prefect");
		
		std::cout << "Form 1: " << pardon1.getName() << ", Sign: " << pardon1.getGradeToSign() 
				  << ", Exec: " << pardon1.getGradeToExecute() << std::endl;
		
		// Test target methods
		std::cout << "Target: " << pardon1.getTarget() << std::endl;
		pardon1.setTarget("Zaphod Beeblebrox");
		std::cout << "Updated Target: " << pardon1.getTarget() << std::endl;
		
		// Test with insufficient signing grade
		Bureaucrat secretary("Secretary", 30);
		try
		{
			secretary.signForm(pardon1); // Should fail
		}
		catch (std::exception& e)
		{
			std::cout << "Expected error (insufficient sign grade): " << e.what() << std::endl;
		}
		
		// Test with sufficient grades
		Bureaucrat president("President", 1);
		president.signForm(pardon1);
		pardon1.execute(president);
		std::cout << "Presidential pardon executed successfully!" << std::endl;
		
		// Test execution with insufficient grade
		Bureaucrat vicePresident("VicePresident", 10);
		vicePresident.signForm(pardon2);
		try
		{
			pardon2.execute(vicePresident); // Should fail
		}
		catch (std::exception& e)
		{
			std::cout << "Expected error (insufficient exec grade): " << e.what() << std::endl;
		}
	}
	catch (std::exception& e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	testHeader("Testing Polymorphism");
	try
	{
		AForm* forms[] = {
			new ShrubberyCreationForm("TestGarden"),
			new RobotomyRequestForm("TestRobot"),
			new PresidentialPardonForm("TestTarget")
		};
		
		Bureaucrat boss("Boss", 1);
		
		for (int i = 0; i < 3; i++)
		{
			std::cout << "Processing form: " << forms[i]->getName() << std::endl;
			boss.signForm(*forms[i]);
			forms[i]->execute(boss);
		}
		
		// Cleanup
		for (int i = 0; i < 3; i++)
		{
			delete forms[i];
		}
	}
	catch (std::exception& e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	testHeader("Testing Copy Constructors and Assignment");
	try
	{
		ShrubberyCreationForm original("Original");
		Bureaucrat signer("Signer", 1);
		signer.signForm(original);
		
		ShrubberyCreationForm copy(original);
		std::cout << "Original signed: " << original.getIsSigned() << std::endl;
		std::cout << "Copy signed: " << copy.getIsSigned() << std::endl;
		std::cout << "Copy target: " << copy.getTarget() << std::endl;
		
		ShrubberyCreationForm assigned("Assigned");
		assigned = original;
		std::cout << "Assigned signed: " << assigned.getIsSigned() << std::endl;
		std::cout << "Assigned target: " << assigned.getTarget() << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	testHeader("Testing Default Constructors");
	try
	{
		ShrubberyCreationForm defaultShrub;
		RobotomyRequestForm defaultRobot;
		PresidentialPardonForm defaultPardon;
		
		std::cout << "Default shrub target: " << defaultShrub.getTarget() << std::endl;
		std::cout << "Default robot target: " << defaultRobot.getTarget() << std::endl;
		std::cout << "Default pardon target: " << defaultPardon.getTarget() << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	std::cout << "\n=== EX02 TESTING COMPLETE ===" << std::endl;
	std::cout << "Check for created files: *_shrubbery" << std::endl;
	return 0;
}

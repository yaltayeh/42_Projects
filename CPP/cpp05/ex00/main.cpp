/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_main00.cpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaltayeh <yaltayeh@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/04 09:15:00 by yaltayeh          #+#    #+#             */
/*   Updated: 2025/11/04 09:15:00 by yaltayeh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Bureaucrat.hpp"
#include <iostream>

void testHeader(const std::string& test)
{
	std::cout << "\n========== " << test << " ==========" << std::endl;
}

int main()
{
	std::cout << "=== EX00: BUREAUCRAT TESTING ===" << std::endl;

	testHeader("Testing Valid Bureaucrat Creation");
	try
	{
		Bureaucrat alice("Alice", 1);
		Bureaucrat bob("Bob", 75);
		Bureaucrat charlie("Charlie", 150);
		
		std::cout << alice << std::endl;
		std::cout << bob << std::endl;
		std::cout << charlie << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	testHeader("Testing Invalid Bureaucrat Creation - Too High Grade");
	try
	{
		Bureaucrat invalid("Invalid", 0);
		std::cout << invalid << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "Caught exception: " << e.what() << std::endl;
	}

	testHeader("Testing Invalid Bureaucrat Creation - Too Low Grade");
	try
	{
		Bureaucrat invalid("Invalid", 151);
		std::cout << invalid << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "Caught exception: " << e.what() << std::endl;
	}

	testHeader("Testing Promotion");
	try
	{
		Bureaucrat worker("Worker", 10);
		std::cout << "Before promotion: " << worker << std::endl;
		worker.promotion();
		std::cout << "After promotion: " << worker << std::endl;
		
		// Test promotion at highest grade
		Bureaucrat top("Top", 1);
		std::cout << "Top bureaucrat before promotion: " << top << std::endl;
		top.promotion(); // Should throw exception
	}
	catch (std::exception& e)
	{
		std::cout << "Caught exception during promotion: " << e.what() << std::endl;
	}

	testHeader("Testing Demotion");
	try
	{
		Bureaucrat worker("Worker", 140);
		std::cout << "Before demotion: " << worker << std::endl;
		worker.demoted();
		std::cout << "After demotion: " << worker << std::endl;
		
		// Test demotion at lowest grade
		Bureaucrat bottom("Bottom", 150);
		std::cout << "Bottom bureaucrat before demotion: " << bottom << std::endl;
		bottom.demoted(); // Should throw exception
	}
	catch (std::exception& e)
	{
		std::cout << "Caught exception during demotion: " << e.what() << std::endl;
	}

	testHeader("Testing Copy Constructor and Assignment");
	try
	{
		Bureaucrat original("Original", 50);
		std::cout << "Original: " << original << std::endl;
		
		Bureaucrat copy(original);
		std::cout << "Copy: " << copy << std::endl;
		
		Bureaucrat assigned("Assigned", 100);
		assigned = original;
		std::cout << "Assigned: " << assigned << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	testHeader("Testing Getters");
	try
	{
		Bureaucrat test("Test", 42);
		std::cout << "Name: " << test.getName() << std::endl;
		std::cout << "Grade: " << test.getGrade() << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	std::cout << "\n=== EX00 TESTING COMPLETE ===" << std::endl;
	return 0;
}

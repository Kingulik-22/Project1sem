#include <iostream>
#include <Windows.h>
#include <random>
#include <string>
#include <sstream>

#include "tinyexpr.h"


int lastScore = 0;
int series = 0;

int random(int from, int to);
int showMenu();
int inputValue(std::string text, int value);
int switchChoise(int value);
std::string generationLineFoGenerator(int hazard, int mode);
bool generationExersize(int hazard);
int generationSeries(int hazard);
bool equationGeneration(int hazard);
int generationEquationSeries(int hazard);
void showStatistic();

int main() {
	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);


	int value;
	int returnCode;
	
	while (true) {
		showMenu();
		value = inputValue("Выбор: ", 0);
		returnCode = switchChoise(value);
		//std::cout << returnCode;	
		if (returnCode == 1000) {
			return(0);
		}
	}
	
}

int random(int from, int to)
{
	// Создаём источник случайности
	std::random_device rd;
	// Создаём генератор (вихрь Мерсенна) и засеваем его
	std::mt19937 gen(rd());
	// Создаём распределение (например, для чисел от 0 до 1)
	std::uniform_int_distribution<> dist(from, to);

	return(dist(gen));
	//я просто стырил эту функцию из одной из прошлых практических
}

int showMenu() {
	//отображение меню
	std::cout << "Математический тренажёр" << std::endl
		<< "1.Решить пример" << std::endl
		<< "2.Серия из 10 примеров" << std::endl
		<< "3.Решить уравнение" << std::endl
		<< "4.Серия из 10 уравнений" << std::endl
		<< "5.Последний результат серии" << std::endl
		<< "6.Выход" << std::endl;
	return(1);
}

int inputValue(std::string text, int value) {
	// переменная value ибозначает ограничения ввода
	if (value == 0)
	{
		std::cout << text;
		int value;
		if (std::cin >> value) {
			return(value);
		}
		else
		{
			return(0);
		}
	}
	// ввод сложности
	else if (value == 1)
	{
		std::cout << text << "[1,3]" << ": ";
		int value;
		if (std::cin >> value) {
			if (value > 0 && value <= 3) {
				return(value);
			}
			else
			{
				std::cout << "Неправельная сложность. По умолчанию 1." << std::endl;
				return(1);
			}
		}
		else
		{
			return(0);
		}
	}
}

int switchChoise(int value) {

	switch (value) {
	case 1:
		system("cls");
		lastScore = generationExersize(inputValue("Cложность", 1));
		series = 1;
		break;
	case 2:
		system("cls");
		lastScore = generationSeries(inputValue("Cложность", 1));
		series = 10;
		system("cls");
		showStatistic();
		break;
	case 3:
		system("cls");
		lastScore = equationGeneration(inputValue("Cложность", 1));
		series = 1;
		break;
	case 4:
		system("cls");
		lastScore = generationEquationSeries(inputValue("Cложность", 1));
		series = 10;
		system("cls");
		showStatistic();
		break;
	case 5:
		system("cls");
		showStatistic();
		break;
	case 6:
		system("cls");
		return(1000);
		break;
	case 1000:
		return(0);
		break;
	case 0:
		system("cls");
		std::cout << "Ошибка ввода. Программа завершает работу.";
		return(1000);
	default:
		break;
		// я устал пытаться обработать не int и решил завершать программу при вводе текста 
		// return(1000) нужен потому что обрабатывать return(0) я не могу т.к.
		// кейсы без ретюрна возвращают тоже 0 и я не могу потом отсортировать когда мне завершить программу
	}
}

std::string generationLineFoGenerator(int hazard, int mode) {
	std::string line = "";
	int lastAdd = random(1, 10);
	int ansver;
	line = line + std::to_string(lastAdd);

	for (hazard; hazard != 0; --hazard) {
		int sign = 0;
		if (mode == 0) {
			sign = random(1, 4);
		}
		else if (mode == 1)
		{
			sign = random(1, 2);
		}
		int addInt = 0;
		switch (sign)
		{
		case 1:
			line = line + " + ";
			addInt = random(1, 20);
			break;
		case 2:
			line = line + " - ";
			addInt = random(1, 20);
			break;
		case 3:
			line = line + " * ";
			addInt = random(1, 20);
			break;
		case 4:
			line = line + " / ";
			bool isShare = false;
			while (isShare == false) {
				addInt = random(1, 20);
				if (lastAdd % addInt == 0) {
					isShare = true;
				}
			}
			break;
		}
		lastAdd = addInt;
		line += std::to_string(addInt);
	}
	return(line);
}

bool generationExersize(int hazard) {
	//std::cout << "В разработке";
	std::string line = generationLineFoGenerator(hazard, 0);
	std::cout << line ;
	int error;
	int result = te_interp(line.c_str(), &error);
	
	if (result == inputValue(" = ", 0)) {
		std::cout << "верно" << std::endl << std::endl;
		return(true);
	}
	else
	{
		std::cout << "не верно" << std::endl << std::endl;
		return(false);
	}

}

int generationSeries(int hazard) {
	int score = 0;
	for (int i = 10; i > 0; i--) {
		score += generationExersize(hazard);
	}
	return(score);
}


// "Желательно"
bool equationGeneration(int hazard) {
	std::string line = generationLineFoGenerator(hazard, 1);
	int error;
	int result = te_interp(line.c_str(), &error);

	std::istringstream iss(line);          // 1. Создаём поток из строки
	std::vector<std::string> tokens;      // 2. Вектор для результатов
	std::string token;                    // 3. Временная переменная для одного токена

	while (iss >> token) {                // 4. Читаем по одному слову
		tokens.push_back(token);          // 5. Добавляем в вектор
	}

	int whereIsX = random(0, tokens.size() / 2 - 1) * 2;
	
	std::string replsedNum = tokens[whereIsX];
	tokens[whereIsX] = "X";


	line = tokens[0];
	tokens.erase(tokens.begin());
	for (std::string i : tokens) {
		line += " " + i;
	}

	
	line += " = " + std::to_string(result);

	std::cout << line << std::endl;
	
	if (std::stoi(replsedNum) == inputValue("X = ", 0)) {
		std::cout << "верно" << std::endl << std::endl;
		return(true);
	}
	else
	{
		std::cout << "не верно" << std::endl << result << std::endl;
		return(false);
	}
}

int generationEquationSeries(int hazard) {
	int score = 0;
	for (int i = 10; i > 0; i--) {
		score += equationGeneration(hazard);
	}
	return(score);
}


void showStatistic() {
	std::cout << "Счёт: " << lastScore << "/" << series << " примеров решено" << std::endl;

	// "Желательно"
	short grade;
	if (lastScore >= series * 0.9)
	{
		grade = 5;
	}
	else if (lastScore >= series * 0.7)
	{
		grade = 4;
	}
	else if (lastScore >= series * 0.5)
	{
		grade = 3;
	}
	else
	{
		grade = 2;
	}
	if (series != 0) {
		std::cout << 100 / series * lastScore << "% - оценка: " << grade << std::endl << std::endl;
	}
	else
	{
		std::cout << "0% - оценка: " << grade << std::endl << std::endl;
	}
}
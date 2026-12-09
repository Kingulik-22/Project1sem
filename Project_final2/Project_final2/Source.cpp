#include <iostream>
#include <Windows.h>
#include <random>
#include <string>

#include "tinyexpr.h"


int lastScore = 0;
int series = 0;

int random(int from, int to);
int showMenu();
int inputValue(std::string text, int value);
int switchChoise(int value);
bool generationExersize(int hazard);
int generationSeries(int hazard);
void showStatistic();

int main() {
	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);


	int value;
	int returnCode;
	
	while (true) {
		showMenu();
		value = inputValue("Выбор", 0);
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
		<< "3.Последний результат серии" << std::endl
		<< "4.Выход" << std::endl;
	return(1);
}

int inputValue(std::string text, int value) {
	// переменная value ибозначает ограничения ввода
	if (value == 0)
	{
		std::cout << text << ": ";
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
		showStatistic();
		break;
	case 3:
		system("cls");
		showStatistic();
		break;
	case 4:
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

bool generationExersize(int hazard) {
	//std::cout << "В разработке";
	std::string line = "";
	int lastAdd = random(1, 10);
	int ansver;
	line = line + std::to_string(lastAdd);
	
	for (hazard; hazard != 0; --hazard) {
		int sign = random(1, 4);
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
	std::cout << line << std::endl;
	int error;
	int result = te_interp(line.c_str(), &error);
	
	if (result == inputValue("Ответ", 0)) {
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

void showStatistic() {
	std::cout << "Счёт: " << lastScore << "/" << series << " примеров решено" << std::endl << std::endl;
}
#include <iostream>
#include <Windows.h>
#include <random>

int lastScore = 0;

int showMenu();
int inputValue(std::string text);
int switchChoise(int value);
bool genertionExersize(int hazard);
int generationSeries(int hazard);
void showStatistic(int score);

int main() {
	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);

	int value;
	int returnCode;
	
	while (true) {
		showMenu();
		value = inputValue("Выбор");
		returnCode = switchChoise(value);
		std::cout << returnCode;
		if (returnCode == 1000) {
			return(0);
		}
	}
	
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

int inputValue(std::string text) {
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

int switchChoise(int value) {

	switch (value) {
	case 1:
		lastScore = genertionExersize(inputValue("Cложность"));
		break;
	case 2:
		lastScore = generationSeries(inputValue("Cложность"));
		break;
	case 3:
		showStatistic(lastScore);
		break;
	case 4:
		return(1000);
		break;
	case 1000:
		return(0);
		break;
	case 0:
		std::cout << "Ошибка ввода. Программа завершает работу.";
		return(1000);
	default:
		break;
		// я устал пытаться обработать не int и решил завершать программу при вводе текста 
		// return(1000) нужен потому что обрабатывать return(0) я не могу т.к.
		// кейсы без ретюрна возвращают тоже 0 и я не могу потом отсортировать когда мне завершить программу
	}
}

bool genertionExersize(int hazard) {
	std::cout << "В разработке";
	return(false);
}

int generationSeries(int hazard) {
	std::cout << "В разработке";
	return(0);
}

void showStatistic(int score) {
	std::cout << "В разработке";
}
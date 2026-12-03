#include <iostream>
#include <Windows.h>
#include <random>

const int SERIES_OF_MATH_EXAMPLE = 10;

class MathLine {
	std::string line;
	int ansver;
};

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

void showMenu() {
	//отображение меню
	std::cout << "Математический тренажёр" << std::endl
		<< "1.Решить пример" << std::endl
		<< "2.Серия из 10 примеров" << std::endl
		<< "3.Последний результат серии" << std::endl 
		<< "4.Выход" << std::endl;
}

int intInput() {
	int input;
	std::cout << "input: ";
	if (std::cin >> input) {
		std::cout << "da";
		return(input);
	}
	else {
		std::cout << "net";
		input = 0;
		return(10);
	}
}


bool generateMath() {
	//генерация примера
	///levelInput()
	//
	std::cout << "В разработке" << std::endl;
	return(0);
}

int generateStreak(int level) {
	//генерация серии примеров
	std::cout << "В разработке";
	return(0);
}

bool switchChoser(int caseInput) {
	switch (caseInput) {
	case 1:
		//вызов функции которая будет генерить пример
		generateMath();
		return(1);
		break;
	case 2:
		//вызов функции которая будет вызывать функцию для генерации примеров 10 раз и обьединять это под общую статистику
		return(1);
		break;
	case 3:
		//статистика последней фунуции
		return(1);
		break;
	case 4:
		std::cout << "конец программы";
		return(0);
		break;
	}
}


int main() {
	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);

	intInput();

	bool isProgram = true;

	while (isProgram) {
		//system("cls");
		showMenu();

		isProgram = switchChoser(intInput());
		
		Sleep(1000);
	}
}
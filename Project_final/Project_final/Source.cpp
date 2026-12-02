#include <iostream>
#include <Windows.h>
#include <random>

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

class mathLine {
	std::string line;
	int ansver;
};

bool generateMath(int level) {
	//генерация примера
	for (level;level != 0;--level) {
		
	}
}


int main() {
	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);

	showMenu();
	while (true) {
		short choiseMenuPunct;
		std::cin >> choiseMenuPunct;
		switch (choiseMenuPunct) {
		case 1:
			//вызов функции которая будет генерить пример
			break;
		case 2:
			//вызов функции которая будет вызывать функцию для генерации примеров 10 раз и обьединять это под общую статистику
			break;
		case 3:
			//статистика последней фунуции
			break;
		default:
			return(0);
			break;
		}
	}
	

	system("pause > nul");
}
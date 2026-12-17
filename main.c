#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include "database.h"

int main(void) {
	Train trains[MAX_TRAINS];
	int mode;
	int n;
	int i;

	system("chcp 1251 > nul");
	setlocale(LC_CTYPE, "RUS");

	printf("Программа учета поездов и поиска рейсов длительностью более %d ч %02d мин\n\n",
		LIMIT_HOURS, LIMIT_MINUTES);

	printf("Выберите способ заполнения данных:\n");
	printf("%d - ввод с клавиатуры\n", MODE_MANUAL);
	printf("%d - использовать тестовые данные\n", MODE_TEST);
	printf("Ваш выбор: ");
	while (scanf("%d", &mode) != 1 || (mode != MODE_MANUAL && mode != MODE_TEST)) {
		clear_buffer();
		printf("Ошибка: введите %d или %d: ", MODE_MANUAL, MODE_TEST);
	}
	clear_buffer();
	printf("\n");

	if (mode == MODE_MANUAL) {
		printf("Введите количество поездов (от %d до %d): ", MIN_TRAINS, MAX_TRAINS);
		while (scanf("%d", &n) != 1 || n < MIN_TRAINS || n > MAX_TRAINS) {
			clear_buffer();
			printf("Ошибка: введите целое число от %d до %d: ", MIN_TRAINS, MAX_TRAINS);
		}
		clear_buffer();
		printf("\n");

		for (i = 0; i < n; i++) {
			trains[i] = input_train(i);
			printf("\n");
		}
	}
	else {
		n = fill_test_trains(trains);
		printf("Загружены тестовые данные (%d поездов):\n\n", n);
		print_all_trains(trains, n);
	}

	print_long_trains(trains, n, LIMIT_TOTAL_MINUTES);

	return 0;
}

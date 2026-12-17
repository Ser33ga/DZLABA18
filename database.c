#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include "database.h"

void clear_buffer(void) {
	int ch;

	while ((ch = getchar()) != '\n' && ch != EOF) {
	}
}

Time input_time(const char *prompt) {
	Time t;

	printf("%s", prompt);
	while (scanf("%d %d", &t.hours, &t.minutes) != TIME_FIELDS ||
		t.hours < 0 || t.hours >= HOURS_PER_DAY ||
		t.minutes < 0 || t.minutes >= MINUTES_PER_HOUR) {
		clear_buffer();
		printf("  Ошибка: введите часы (0..23) и минуты (0..59) через пробел: ");
	}
	clear_buffer();

	return t;
}

Train input_train(int index) {
	Train t;

	printf("Поезд %d:\n", index + 1);

	printf("  Номер поезда: ");
	while (scanf("%d", &t.number) != 1 || t.number <= 0) {
		clear_buffer();
		printf("  Ошибка: введите положительный номер поезда: ");
	}
	clear_buffer();

	do {
		printf("  Пункт отбытия: ");
		if (fgets(t.dep_point, CITY_LEN, stdin) == NULL) {
			t.dep_point[0] = '\0';
			break;
		}
		t.dep_point[strcspn(t.dep_point, "\r\n")] = '\0';
	} while (t.dep_point[0] == '\0');

	t.dep_time = input_time("  Время отбытия (часы минуты): ");

	do {
		printf("  Пункт прибытия: ");
		if (fgets(t.arr_point, CITY_LEN, stdin) == NULL) {
			t.arr_point[0] = '\0';
			break;
		}
		t.arr_point[strcspn(t.arr_point, "\r\n")] = '\0';
	} while (t.arr_point[0] == '\0');

	t.arr_time = input_time("  Время прибытия (часы минуты): ");

	return t;
}

int fill_test_trains(Train trains[]) {
	Train sample[TEST_TRAINS_COUNT] = {
		{ 102, "Москва", { 8, 15 }, "Воронеж", { 15, 45 } },
		{ 740, "Москва", { 9, 0 }, "Воронеж", { 15, 25 } },
		{ 25, "Воронеж", { 21, 30 }, "Москва", { 5, 10 } },
		{ 46, "Липецк", { 10, 0 }, "Казань", { 17, 20 } },
		{ 114, "Санкт-Петербург", { 19, 40 }, "Нижний Новгород", { 6, 15 } },
		{ 82, "Белгород", { 14, 10 }, "Курск", { 16, 45 } }
	};
	int i;

	for (i = 0; i < TEST_TRAINS_COUNT; i++) {
		trains[i] = sample[i];
	}

	return TEST_TRAINS_COUNT;
}

int calc_duration_minutes(Time dep, Time arr) {
	int dep_min;
	int arr_min;
	int diff;

	dep_min = dep.hours * MINUTES_PER_HOUR + dep.minutes;
	arr_min = arr.hours * MINUTES_PER_HOUR + arr.minutes;
	diff = arr_min - dep_min;

	if (diff < 0) {
		diff += MINUTES_PER_DAY;
	}

	return diff;
}

void print_train(Train t, int duration) {
	int hours;
	int minutes;

	hours = duration / MINUTES_PER_HOUR;
	minutes = duration % MINUTES_PER_HOUR;

	printf("Поезд №%d\n", t.number);
	printf("  Отбытие:  %s (%02d:%02d)\n", t.dep_point, t.dep_time.hours, t.dep_time.minutes);
	printf("  Прибытие: %s (%02d:%02d)\n", t.arr_point, t.arr_time.hours, t.arr_time.minutes);
	printf("  Время в пути: %d ч %02d мин\n", hours, minutes);
}

void print_all_trains(const Train trains[], int n) {
	int i;
	int duration;

	for (i = 0; i < n; i++) {
		duration = calc_duration_minutes(trains[i].dep_time, trains[i].arr_time);
		print_train(trains[i], duration);
		printf("\n");
	}
}

void print_long_trains(const Train trains[], int n, int limit_minutes) {
	int i;
	int duration;
	int found;
	int limit_h;
	int limit_m;

	found = 0;
	limit_h = limit_minutes / MINUTES_PER_HOUR;
	limit_m = limit_minutes % MINUTES_PER_HOUR;

	printf("Поезда, время пребывания в пути которых превышает %d ч %02d мин:\n\n",
		limit_h, limit_m);

	for (i = 0; i < n; i++) {
		duration = calc_duration_minutes(trains[i].dep_time, trains[i].arr_time);
		if (duration > limit_minutes) {
			print_train(trains[i], duration);
			printf("\n");
			found++;
		}
	}

	if (found == 0) {
		printf("Поездов с временем в пути более %d ч %02d мин не найдено.\n",
			limit_h, limit_m);
	}
}

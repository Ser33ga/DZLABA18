#define MIN_TRAINS 5
#define MAX_TRAINS 10
#define TEST_TRAINS_COUNT 6
#define CITY_LEN 64
#define HOURS_PER_DAY 24
#define MINUTES_PER_HOUR 60
#define MINUTES_PER_DAY (HOURS_PER_DAY * MINUTES_PER_HOUR)
#define LIMIT_HOURS 7
#define LIMIT_MINUTES 20
#define LIMIT_TOTAL_MINUTES (LIMIT_HOURS * MINUTES_PER_HOUR + LIMIT_MINUTES)
#define TIME_FIELDS 2
#define MODE_MANUAL 1
#define MODE_TEST 2

typedef struct {
	int hours;
	int minutes;
} Time;

typedef struct {
	int number;
	char dep_point[CITY_LEN];
	Time dep_time;
	char arr_point[CITY_LEN];
	Time arr_time;
} Train;

void clear_buffer(void);
Time input_time(const char *prompt);
Train input_train(int index);
int fill_test_trains(Train trains[]);
int calc_duration_minutes(Time dep, Time arr);
void print_train(Train t, int duration);
void print_all_trains(const Train trains[], int n);
void print_long_trains(const Train trains[], int n, int limit_minutes);


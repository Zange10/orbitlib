#ifndef ORBITLIB_ORBITLIB_DATETIME_H
#define ORBITLIB_ORBITLIB_DATETIME_H


/**
 * @brief ISO ("Earth time"; UT0 = 2000-01-01T12:00; 1y = 12M = 365.25d; 1d = 24h)  -  ISO ordinal date ("Earth time"; UT0 = 2000-01-01T12:00; 1y = 365.25d; 1d = 24h)  -  Kerbal imitating ISO (UT0 = 0001-001T00:00; 1y = 365d; 1d = 24h)
 */
enum DateType {DATE_ISO, DATE_ORD, DATE_CUSTOM};

typedef struct DateSystem {
	enum DateType date_type;
	int days_per_year;
	int hours_per_day;
} DateSystem;

/**
 * @brief Represents a date and time with year, month, day, hour, minute, and second components
 */
typedef struct Datetime {
	int y;       /**< Year */
	int m;       /**< Month */
	int d;       /**< Day */
	int h;       /**< Hour */
	int min;     /**< Minute */
	double s;    /**< Seconds */
	DateSystem date_system;    /**< Type of date (ISO ("Earth time"), Custom (Days per year & hours per day)) */
} Datetime;


/**
 * @brief Determines the epoch (in days) from the time (in seconds) since UT0
 *
 * @param t_in_sec Time since UT0 in seconds
 * @param ut0 Epoch of UT0 in days
 * @param date_system Type of the date (ISO, ordinal ISO or custom)
 *
 * @return The epoch in days
 */
double seconds2epoch(double t_in_sec, double ut0, DateSystem date_system);

/**
 * @brief Determines the seconds since UT0 of given epoch
 *
 * @param epoch Epoch in days
 * @param ut0 Epoch of UT0 in days
 * @param date_system Type of the date (ISO, ordinal ISO or custom)
 *
 * @return Seconds since UT0
 */
double epoch2seconds(double epoch, double ut0, DateSystem date_system);


/**
 * @brief Returns the hours per day for the given date system
 *
 * @param date_system Type of the date (ISO, ordinal ISO or custom)
 *
 * @return hours per day for the given date system
 */
int hrs_per_day(DateSystem date_system);


/**
 * @brief Returns the seconds per day for the given date system
 *
 * @param date_system Type of the date (ISO, ordinal ISO or custom)
 *
 * @return seconds per day for the given date system
 */
int secs_per_day(DateSystem date_system);


/**
 * @brief Prints date in the format [ISO] YYYY-MM-DD hh:mm:ss.f (ISO 8601), [KER] YYYY-DDD hh:mm:ss (Kerbal time) or [ILK] YYYY-DDD hh:mm:ss (ISO-like Kerbal time)
 *
 * @param date The date to be printed
 * @param line_break Is 0 if no line break should follow and 1 if otherwise
 */
void print_date(Datetime date, int line_break);


/**
 * @brief Checks whether a string is in the correct date format
 *
 * @param s The string to be parsed into date
 * @param date_type Type of the date (ISO, Kerbal, ISO-like Kerbal)
 *
 * @return 1 if valid format, 0 otherwise
 */
int is_string_valid_date_format(const char *s, enum DateType date_type);


/**
 * @brief Returns a string with the date (ISO 8601 or Kerbal time)
 *
 * @param date The date to be converted to a string
 * @param s The string the date should be saved in
 * @param clocktime Set to 1 if clocktime should be shown, 0 if only date should be shown
 */
void date_to_string(Datetime date, char *s, int clocktime);

/**
 * @brief Returns a string with the clocktime (hh:mm or hh:mm:ss)
 *
 * @param date The date to be converted to a string
 * @param s The string the date should be saved in
 * @param seconds Set to 1 if seconds should be shown, 0 if only hours and minutes should be shown
 */
void clocktime_to_string(Datetime date, char *s, int seconds);


/**
 * @brief Parses string and returns date (ISO 8601 or Kerbal time) (excluding time)
 *
 * @param s The string to be parsed into date
 * @param date_system Type of the date (ISO, ordinal ISO or custom)
 *
 * @return The date parsed from the given string
 */
Datetime date_from_string(char *s, DateSystem date_system);


/**
 * @brief Converts date format to Julian Date
 *
 * @param date The date to be converted
 *
 * @return The Julian Date
 */
double convert_date_JD(Datetime);


/**
 * @brief Converts Julian Date to date format
 *
 * @param JD The Julian Date to be converted
 * @param date_system Type of the date (ISO, ordinal ISO or custom)
 *
 * @return The resulting Date struct
 */
Datetime convert_JD_date(double JD, DateSystem date_system);


/**
 * @brief changes the Julian Date by the delta time given
 *
 * @param delta_years Years to add or subtract
 * @param delta_months Months to add or subtract
 * @param delta_days Days to add or subtract
 * @param date_system Type of the date (ISO, ordinal ISO or custom)
 *
 * @return The changed Julian Date
 */
double jd_change_date(double jd, int delta_years, int delta_months, double delta_days, DateSystem date_system);


/**
 * @brief calculates the date difference (days, hours, minutes, seconds) between two julian dates
 *
 * @param jd0 Initial Epoch / Julian Date
 * @param jd1 Second Epoch / Julian Date (if greater than jd0, result is positive)
 * @param date_system Type of the date (ISO, ordinal ISO or custom)
 *
 * @return The difference between Julian Dates as a Date (years, days, hours, minutes, seconds)
 */
Datetime get_date_difference_from_epochs(double jd0, double jd1, DateSystem date_system);


/**
 * @brief changes the type of the date
 *
 * @param date The date to be changed
 * @param new_date_system New type of the date (ISO, ordinal ISO or custom)
 *
 * @return The date with the desired date type
 */
Datetime change_date_system(Datetime date, DateSystem new_date_system);



#endif //ORBITLIB_ORBITLIB_DATETIME_H

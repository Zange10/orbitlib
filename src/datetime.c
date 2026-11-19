#include "orbitlib_datetime.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>


#define J2000_UT0 2451545.0		// 2000-01-01T12:00
#define J2000_UT1950 2433282.5	// 1950-01-01T00:00

double seconds2epoch(double t_in_sec, double ut0, DateSystem date_system) {
	double hrs = 24;
	if(date_system.date_type == DATE_CUSTOM) hrs = date_system.hours_per_day;
	return t_in_sec/(hrs*60*60) + ut0;
}

double epoch2seconds(double epoch, double ut0, DateSystem date_system) {
	double hrs = 24;
	if(date_system.date_type == DATE_CUSTOM) hrs = date_system.hours_per_day;
	return (epoch-ut0)*hrs*60*60;
}

int hrs_per_day(DateSystem date_system) {
	if(date_system.date_type != DATE_CUSTOM) return 24;
	return date_system.hours_per_day;
}

int secs_per_day(DateSystem date_system) {
	if(date_system.date_type != DATE_CUSTOM) return 86400;
	return date_system.hours_per_day*60*60;
}

void print_date(Datetime date, int line_break) {
	if(date.date_system.date_type == DATE_ISO) {
		printf("%d-%02d-%02d %02d:%02d:%06.3f", date.y, date.m, date.d, date.h, date.min, date.s);
	} else {
		printf("%d-%03d %02d:%02d:%06.3f", date.y, date.d, date.h, date.min, date.s);
	}
	if(line_break) printf("\n");
}

int is_string_valid_date_format(const char *s, enum DateType date_type) {
	int y, m, d, matches;
	switch(date_type) {
		case DATE_ISO:
			matches = sscanf(s, "%d-%d-%d", &y, &m, &d);
			if (matches != 3) return 0;
			if (m < 1 || m > 12 || d < 1 || d > 31) return 0;
			break;
		case DATE_ORD:
			matches = sscanf(s, "%d-%d", &y, &d);
			if (matches != 2) return 0;
			if (d < 1 || d > 366) return 0;
			break;
		default:
			matches = sscanf(s, "%d-%d", &y, &d);
			if (matches != 2) return 0;
			break;
	}
	return 1; // Date format is valid
}

void date_to_string(Datetime date, char *s, int clocktime) {
	if(date.date_system.date_type == DATE_ISO)
		sprintf(s, "%d-%02d-%02d", date.y, date.m, date.d);
	else
		sprintf(s, "%d-%03d", date.y, date.d);
	if(clocktime) sprintf(s,"%s %02d:%02d:%02.0f", s, date.h, date.min, date.s);
}

void clocktime_to_string(Datetime date, char *s, int seconds) {
	sprintf(s,"%02d:%02d", date.h, date.min);
	if(seconds) sprintf(s,"%s:%02.0f", s, date.s);
}

Datetime date_from_string(char *s, DateSystem date_system) {
	int year, month, day;	// "yyyy-mm-dd" (ISO 8601)  else  "yyyy-ddd"
	char *ptr;
	
	// Extract year
	year = (int) strtol(s, &ptr, 10);
	ptr++; // Move past the '-'
	
	// Extract month (only with ISO time)
	if(date_system.date_type == DATE_ISO) {
		month = (int) strtol(ptr, &ptr, 10);
		ptr++; // Move past the '-'
	} else month = 0;
	
	// Extract day
	day = (int) strtol(ptr, &ptr, 10);
	Datetime date = {year, month, day, .date_system=date_system};
	return date;
}

Datetime convert_JD_date_iso(double JD, DateSystem date_system) {
	Datetime date = {0,0,0,0,0,0, date_system};
	
	JD -= J2000_UT0-0.5;	// subtract 2000-01-01T00:00
	date.y = 2000;
	if(JD < 0) {
		date.y--;
		while(JD < -365 - (date.y % 4 == 0)) {
			JD += 365 + (date.y % 4 == 0);	// boolean to add one (for leap year)
			date.y--;
		}
		JD += 365 + (date.y % 4 == 0);	// boolean to add one (for leap year)
	} else {
		while(JD > 364 + (date.y % 4 == 0)) {	// 364, because day 0 exists
			JD -= 365 + (date.y % 4 == 0);	// boolean to add one (for leap year)
			date.y++;
		}
	}

	if(date_system.date_type == DATE_ISO) {
		date.m = 1;
		for(int i = 1; i < 12; i++) {
			int month_days;
			if(i == 1 || i == 3 || i == 5 || i == 7 || i == 8 || i == 10) month_days = 31;
			else if(i == 4 || i == 6 || i == 9 || i == 11) month_days = 30;
			else {
				if(date.y%4 == 0) month_days = 29;
				else month_days = 28;
			}
			JD -= month_days;
			if(JD < 0) {
				JD += month_days;
			} else {
				date.m++;
			}
		}
	}

	date.d = (int)JD + 1;
	JD -= (int)JD;
	
	date.h = (int) (JD * 24.0);
	JD -= (double)date.h/24;
	date.min = floor(JD * 24 * 60);
	JD -= (double)date.min/(24*60);
	date.s = JD*86400;
	if(date.s > 59.999) {
		date.s = 0;
		date.min++;
		if(date.min > 59.999) {
			date.min = 0;
			date.h++;
		}
	}
	return date;
}

Datetime convert_JD_date_custom(double JD, DateSystem date_system) {
	Datetime date = {.y = 1, .d = 1, .date_system = date_system};
	
	date.y += (int)(JD / date_system.days_per_year);
	
	if(JD >= 0)	JD -= (date.y-1) * date_system.days_per_year;	// negative 1 because starts with 1
	else {
		date.y--; // negative 1 because starts with 1
		JD -= (date.y-1) * date_system.days_per_year;	// because jd=-10 should become day=max
	}
	
	date.d += (int)JD;
	JD -= (int)JD;

	int hrs = hrs_per_day(date_system);

	date.h = (int) (JD * hrs);
	JD -= (double)date.h/hrs;
	date.min = floor(JD * hrs * 60);
	JD -= (double)date.min/(hrs * 60);
	date.s = JD*(hrs*60*60);
	if(date.s > 59.999) {
		date.s = 0;
		date.min++;
		if(date.min > 59.999) {
			date.min = 0;
			date.h++;
			if(date.h >= hrs) {
				date.d++;
				date.h -= hrs;
				if(date.d > date_system.days_per_year) {
					date.y++;
					date.d -= date_system.days_per_year;
				}
			}
		}
	}
	return date;
}

Datetime convert_JD_date(double JD, DateSystem date_system) {
	if(date_system.date_type == DATE_ISO || date_system.date_type == DATE_ORD) return convert_JD_date_iso(JD, date_system);
	return convert_JD_date_custom(JD, date_system);
}

double convert_date_JD_iso(Datetime date) {
	double J = J2000_UT0-0.5;     // 2000-01-01 00:00
	int diff_year = date.y-2000;
	int year_part = diff_year * 365.25;
	if(date.y < 2000 || date.y%4 == 0) J -= 1; // leap years do leap day themselves after 2000
	
	int month_part = 0;
	if(date.date_system.date_type == DATE_ISO) {
		for(int i = 1; i < 12; i++) {
			if(i==date.m) break;
			if(i == 1 || i == 3 || i == 5 || i == 7 || i == 8 || i == 10) month_part += 31;
			else if(i == 4 || i == 6 || i == 9 || i == 11) month_part += 30;
			else {
				if(date.y%4 == 0) month_part += 29;
				else month_part += 28;
			}
		}
	}
	
	J += month_part+year_part+date.d;
	J += (double)date.h/24 + (double)date.min/(24*60) + date.s/(24*60*60);
	return J;
}

double convert_date_JD_custom(Datetime date) {
	// -1 for year and day because UT0: 0001-01T00:00
	double J = (date.y-1)*date.date_system.days_per_year;
	J += date.d-1;

	int hrs = date.date_system.hours_per_day;
	J += (double)date.h/hrs;
	J += (double)date.min/(hrs*60);
	J += date.s/(hrs*60*60);
	return J;
}

double convert_date_JD(Datetime date) {
	if(date.date_system.date_type == DATE_ISO || date.date_system.date_type == DATE_ORD) return convert_date_JD_iso(date);
	else return convert_date_JD_custom(date);
}

double jd_change_date(double jd, int delta_years, int delta_months, double delta_days, DateSystem date_system) {
	jd += delta_days;
	Datetime date = convert_JD_date(jd, date_system);
	
	// Kerbal and ISO-like Kerbal have no months
	if(date_system.date_type == DATE_ISO) {
		date.m += delta_months;
		while(date.m > 12) {
			date.m -= 12;
			date.y++;
		}
		while(date.m < 1) {
			date.m += 12;
			date.y--;
		}
	}
	
	date.y += delta_years;
	jd = convert_date_JD(date);
	return jd;
}

Datetime get_date_difference_from_epochs(double jd0, double jd1, DateSystem date_system) {
	double epoch_diff = jd1 - jd0;
	Datetime date = {0, 0};
	int hrs = 24;
	if(date_system.date_type == DATE_CUSTOM) hrs = date_system.hours_per_day;
	// floating-point imprecision when converting to seconds 1 -> 0.999997
	if(fmod(epoch_diff*(hrs*60*60), 1) > 0.9) epoch_diff += 1.0/(hrs*60*60*10);
	if(fmod(epoch_diff*(hrs*60*60), 1) < -0.9) epoch_diff -= 1.0/(hrs*60*60*10);

	date.d = (int) epoch_diff;
	epoch_diff -= date.d;
	date.h = (int) (epoch_diff*hrs) % hrs;
	date.min = (int) (epoch_diff*hrs*60) % 60;
	date.s = (int) (epoch_diff*(hrs*60*60)) % 60;
	return date;
}

Datetime change_date_system(Datetime date, DateSystem new_date_system) {
	double jd = convert_date_JD(date);
	if(date.date_system.date_type != DATE_CUSTOM && new_date_system.date_type == DATE_CUSTOM) jd -= J2000_UT1950;
	if(date.date_system.date_type == DATE_CUSTOM && date.date_system.date_type != DATE_CUSTOM) jd += J2000_UT1950;
	return convert_JD_date(jd, new_date_system);
}
/*
 * srtTime.h
 *
 *  Created on: Mar 25, 2017
 *      Author: singhtaj
 */

#ifndef SRTTIME_H_
#define SRTTIME_H_

#include <string>
#include <iostream>
class srtTime
{
public:
	srtTime();
	srtTime(std::string& str);
	explicit srtTime(unsigned long tval);
	~srtTime();

	friend std::ostream& operator << (std::ostream& out, const srtTime& obj);
	srtTime operator + (const srtTime& rhs);
	srtTime operator - (const srtTime& rhs);
	bool operator < (const srtTime& rhs);
	bool operator > (const srtTime& rhs);
	unsigned long timeval() const;
private:
	unsigned int m_hh;
	unsigned int m_mm;
	unsigned int m_ss;
	unsigned int m_ms;

};


#endif /* SRTTIME_H_ */

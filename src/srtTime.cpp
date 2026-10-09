/*
 * srtTime.cpp
 *
 *  Created on: Mar 25, 2017
 *      Author: singhtaj
 */

#include "srtTime.h"
#include <stdio.h>
#include <iomanip>
using namespace std;

#define ADJUST_TIME_OVERFLOW(X, Y, LIM)	\
	if(X >= LIM)	{	X = X - LIM; Y = Y + 1;	}
srtTime::srtTime()
{
	m_hh=0;
	m_mm=0;
	m_ss=0;
	m_ms=0;
}
srtTime::srtTime(std::string& str)
{
	sscanf(str.c_str(), "%u:%u:%u,%u", &m_hh, &m_mm, &m_ss, &m_ms);
}
srtTime::srtTime(unsigned long tval)
{
	m_ms=tval%1000;
	tval = tval - m_ms;
	tval = tval/1000;

	m_ss=tval%60;
	tval = tval - m_ss;
	tval = tval/60;

	m_mm=tval%60;
	tval = tval - m_mm;
	tval = tval/60;

	m_hh=tval;
}
srtTime::~srtTime()
{

}

std::ostream& operator << (std::ostream& out, const srtTime& obj)
{
	ios::fmtflags f(out.flags());
	out<<setw(2)<<setfill('0')<<obj.m_hh<<":";
	out<<setw(2)<<setfill('0')<<obj.m_mm<<":";
	out<<setw(2)<<setfill('0')<<obj.m_ss<<",";
	out<<setw(3)<<setfill('0')<<obj.m_ms;
	out.flags(f);
	return out;
}

unsigned long srtTime::timeval() const
{
	return (unsigned long)(m_ms + m_ss*1000 + m_mm*(60*1000) + m_hh*(60*60*1000));
}

srtTime srtTime::operator + (const srtTime& rhs)
{
	unsigned long t1 = timeval();
	unsigned long t2 = rhs.timeval();

#if 0
	res.m_ms = m_ms + rhs.m_ms;
	ADJUST_TIME_OVERFLOW(res.m_ms, res.m_ss, 1000)

	res.m_ss = m_ss + rhs.m_ss;
	ADJUST_TIME_OVERFLOW(res.m_ss, res.m_mm, 60)

	res.m_mm = m_mm + rhs.m_mm;
	ADJUST_TIME_OVERFLOW(res.m_mm, res.m_hh, 60)

	res.m_hh = m_hh + rhs.m_hh;
#endif
	return srtTime(t1+t2);
}
srtTime srtTime::operator - (const srtTime& rhs)
{
	unsigned long t1 = timeval();
	unsigned long t2 = rhs.timeval();
	unsigned long t3;
	if(t1 > t2)
		t3=t1-t2;
	else
		t3=t2-t1;
	return srtTime(t3);
}
bool srtTime::operator < (const srtTime& rhs)
{
	unsigned long t1 = timeval();
	unsigned long t2 = rhs.timeval();
	if(t1 < t2)
		return true;
	return false;
}
bool srtTime::operator > (const srtTime& rhs)
{
	unsigned long t1 = timeval();
	unsigned long t2 = rhs.timeval();
	if(t1 > t2)
		return true;
	return false;
}



/*
 * srtDialog.cpp
 *
 *  Created on: Mar 25, 2017
 *      Author: singhtaj
 */
#include "srtDialog.h"
#include <iostream>
#include <sstream>
using namespace std;

srtDialog::srtDialog(string& sDialog)
{
	stringstream istr(sDialog);
	string tstr, line;

	m_completeDialog = sDialog;

	istr>>m_dialogid;	//first line, dialog id
	istr>>tstr;			//second line, starttime --> endtime

	m_startTime = new srtTime(tstr);

	istr>>line;

	istr>>tstr;
	m_endTime = new srtTime(tstr);

	getline(istr, line);
	if(line != "")
	{
		m_dialog = line;
		m_dialog += "\n";
	}

	while(!istr.eof())
	{
		getline(istr, line);
		if(line != "")
		{
			m_dialog += line;
			m_dialog += "\n";
		}
	}
}

srtDialog::~srtDialog()
{
	delete m_startTime;
	delete m_endTime;
}

void srtDialog::changeTime(srtTime& offset, int dir)
{
	if(dir == 0)	//positive
	{
		*m_startTime = *m_startTime + offset;
		*m_endTime = *m_endTime + offset;
	}
	else	//negative
	{
		*m_startTime = *m_startTime - offset;
		*m_endTime = *m_endTime - offset;
	}
}
std::ostream& operator << (std::ostream& out, const srtDialog& obj)
{
	out<<obj.m_dialogid<<endl;
	out<<*obj.m_startTime<<" --> "<<*obj.m_endTime<<endl;
	out<<obj.m_dialog;

	return out;
}




/*
 * srtDialog.h
 *
 *  Created on: Mar 25, 2017
 *      Author: singhtaj
 */

#ifndef SRTDIALOG_H_
#define SRTDIALOG_H_

#include "srtTime.h"
#include <string>
#include <iostream>

class srtDialog
{
public:
	srtDialog(std::string& sDialog);
	~srtDialog();

	void changeTime(srtTime& offset, int dir);
	srtTime *startTime() { return m_startTime; }
	srtTime *endTime()	{ return m_endTime; }
	friend std::ostream& operator << (std::ostream& out, const srtDialog& obj);
private:
	std::string m_completeDialog;
	srtTime *m_startTime;
	srtTime *m_endTime;
	std::string m_dialog;
	unsigned int m_dialogid;
};



#endif /* SRTDIALOG_H_ */

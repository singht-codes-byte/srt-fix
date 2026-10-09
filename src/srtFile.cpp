/*
 * srtFile.cpp
 *
 *  Created on: Mar 25, 2017
 *      Author: singhtaj
 */
#include "srtFile.h"
#include <strstream>
using namespace std;

srtFile::srtFile(char* fname)
{
	string line;
	string dialog;
	srtDialog *p_dialog;
	m_inFile.open(fname);
	if (!m_inFile.is_open())
		return;

	while(!m_inFile.eof())
	{
		getline(m_inFile, line);
		if ((line == "") && (dialog != ""))
		{
			p_dialog = new srtDialog(dialog);
			m_vDialogs.push_back(p_dialog);

			dialog = "";
		}
		else
		{
			dialog += line;
			dialog += "\n";
		}
	}
	m_inFile.close();
}

srtFile::~srtFile()
{
	for(vector<srtDialog *>::iterator iter = m_vDialogs.begin(); iter != m_vDialogs.end(); iter++)
	{
		delete (*iter);
	}
	m_vDialogs.clear();
}

bool srtFile::fixSrtFile(srtTime startTime, srtTime endTime)
{
	unsigned long numDialogs = m_vDialogs.size();

	srtTime reqDiff = endTime - startTime;
	cout<<"Target movie diff: "<<reqDiff<<endl;
	srtTime actualDiff = *(m_vDialogs[numDialogs-1]->startTime()) - *(m_vDialogs[0]->startTime());
	cout<<"Original srt movie diff: "<<actualDiff<<endl;
	srtTime delta = actualDiff - reqDiff;
	int deltadir = (actualDiff > reqDiff)?1:0;
	cout<<"Delta error: "<<delta<<" dir(1 is -ve) "<<deltadir<<endl;
	unsigned long udelta = delta.timeval();

	int dir = (*(m_vDialogs[0]->startTime()) > startTime)?1:0;
	srtTime offset = startTime - *(m_vDialogs[0]->startTime());
	cout<<"Offset: "<<offset<<" dir(1 is -ve) "<<dir<<endl;

	srtDialog *pDialog;
	unsigned int i=0;
	unsigned long currentOffset;
	srtTime deltaError;
	for(vector<srtDialog *>::iterator iter = m_vDialogs.begin(); iter != m_vDialogs.end(); iter++, i++)
	{
		pDialog = *iter;

		pDialog->changeTime(offset, dir);	//offset

		currentOffset = (*(pDialog->startTime()) - *(m_vDialogs[0]->startTime())).timeval();
		if(currentOffset)
		{
			deltaError = srtTime(((unsigned long long)currentOffset*udelta)/actualDiff.timeval());
			pDialog->changeTime(deltaError, deltadir);
		}
	}
	return true;
}

bool srtFile::saveSrtFile(char *ofname)
{
	m_outFile.open(ofname);
	if (!m_outFile.is_open())
		return false;

	for(vector<srtDialog *>::iterator iter = m_vDialogs.begin(); iter != m_vDialogs.end(); iter++)
	{
		m_outFile<<*(*iter)<<endl;
	}
	m_outFile.close();
	return true;
}





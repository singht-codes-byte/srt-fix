/*
 * srtFile.h
 *
 *  Created on: Mar 25, 2017
 *      Author: singhtaj
 */

#ifndef SRTFILE_H_
#define SRTFILE_H_

#include "srtDialog.h"
#include "srtTime.h"
#include <vector>
#include <fstream>

class srtFile
{
public:
	srtFile(char* fname);
	~srtFile();

	bool fixSrtFile(srtTime startTime, srtTime endTime);
	bool saveSrtFile(char *ofname);
private:
	std::vector<srtDialog *> m_vDialogs;
	std::ifstream m_inFile;
	std::ofstream m_outFile;

};



#endif /* SRTFILE_H_ */

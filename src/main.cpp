/*
 * main.cpp
 *
 *  Created on: Mar 25, 2017
 *      Author: singhtaj
 */

#include <iostream>
#include "srtFile.h"
using namespace std;

int main(int argc, char* argv[])
{
#if 1
	if(argc != 4)
	{
		cout<<"Wrong parameters."<<endl;
		cout<<"Usage: srtFix <filename> <starttime> <endtime>"<<endl;
		return 1;
	}

	srtFile sfile(argv[1]);
	string start(argv[2]);
	string end(argv[3]);
#else
	srtFile sfile("some_movie.srt");
	string start("00:00:44,000");
	string end("02:02:36,000");
#endif
	sfile.fixSrtFile(srtTime(start), srtTime(end));
	sfile.saveSrtFile("outfile.srt");

	cout<<"Success!! outfile.srt"<<endl;
	return 0;
}



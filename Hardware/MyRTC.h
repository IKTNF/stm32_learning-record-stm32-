#include <time.h>
#ifndef __MyRTC_H
#define __MyRTC_H
extern struct tm Mytime;
void MyRTC_Init(void);
void SetTime(void);
void MyRTC_Readtime(void);

#endif

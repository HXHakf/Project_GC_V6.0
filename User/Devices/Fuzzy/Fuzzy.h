#ifndef __FUZZY_H
#define __FUZZY_H
#define Kp_NB	0.6 	
//-100~-66.6		0
#define Kp_NM	0.7	
//-66.6~-33.3		1
#define Kp_NS	0.9	
//-33.3~-00.0		2
#define Kp_ZO	1.0		
//+00.0~+33.3		3
#define Kp_PS	1.1		
//+33.3~+66.6		4
#define Kp_PM	1.2
//+66.6~+100		5
#define Kp_PB	1.3

#define Ki_NB	0.75
#define Ki_NM	0.8
#define Ki_NS	0.9
#define Ki_ZO	1.05
#define Ki_PS	1.1
#define Ki_PM	1.2
#define Ki_PB	1.25


#define Kd_NB	0.7
#define Kd_NM	0.8
#define Kd_NS	0.9
#define Kd_ZO	1.0
#define Kd_PS	1.1
#define Kd_PM	1.2
#define Kd_PB	1.3

// 位置相关比例系数模糊集合定义（示例值，需根据实际系统调整）
#define Pos_Kp_PB  2.5f    // 正大(Positive Big)
#define Pos_Kp_PM  1.8f    // 正中(Positive Medium)
#define Pos_Kp_PS  0.9f    // 正小(Positive Small)
#define Pos_Kp_ZO  1.0f    // 零(Zero)
#define Pos_Kp_NS  -0.9f   // 负小(Negative Small)
#define Pos_Kp_NM  -1.8f   // 负中(Negative Medium)
#define Pos_Kp_NB  -2.5f   // 负大(Negative Big)

extern float Table_P[7][7]	;						
extern float Table_I[7][7];
extern float Table_D[7][7]	;	
extern float Pos_Table_P[7][7];
float De_Fuzzy(float Line_Data,float Row_Data,float Table[7][7]) ;
float Normalization(float Data,float MAX_LIMIT);
float LinearQuantization(float data,int *Area,float *Slave);

#endif


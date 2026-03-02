#include "Fuzzy.h"
//	https://cloud.tencent.com/developer/article/2076397 
float Table_P[7][7]={{Kp_PB	,Kp_PB	,Kp_PM	,Kp_PM	,Kp_PS	,Kp_ZO	,Kp_ZO},
										 {Kp_PB	,Kp_PB	,Kp_PM	,Kp_PS	,Kp_PS	,Kp_ZO	,Kp_NS},
										 {Kp_PM	,Kp_PM	,Kp_PM	,Kp_PS	,Kp_ZO	,Kp_NS	,Kp_NS},
										 {Kp_PM	,Kp_PM	,Kp_PS	,Kp_ZO	,Kp_NS	,Kp_NM	,Kp_NM},
										 {Kp_PS	,Kp_PS	,Kp_ZO	,Kp_NS	,Kp_NS	,Kp_NM	,Kp_NM},		
										 {Kp_PS	,Kp_ZO	,Kp_NS	,Kp_NM	,Kp_NM	,Kp_NM	,Kp_NB},
										 {Kp_ZO	,Kp_ZO	,Kp_NM	,Kp_NM	,Kp_NM	,Kp_NB	,Kp_NB}};

float Pos_Table_P[7][7] = {
    {Pos_Kp_PB, Pos_Kp_PB, Pos_Kp_PM, Pos_Kp_PM, Pos_Kp_PS, Pos_Kp_ZO, Pos_Kp_ZO},
    {Pos_Kp_PB, Pos_Kp_PB, Pos_Kp_PM, Pos_Kp_PS, Pos_Kp_PS, Pos_Kp_ZO, Pos_Kp_NS},
    {Pos_Kp_PM, Pos_Kp_PM, Pos_Kp_PM, Pos_Kp_PS, Pos_Kp_ZO, Pos_Kp_NS, Pos_Kp_NS},
    {Pos_Kp_PM, Pos_Kp_PM, Pos_Kp_PS, Pos_Kp_ZO, Pos_Kp_NS, Pos_Kp_NM, Pos_Kp_NM},
    {Pos_Kp_PS, Pos_Kp_PS, Pos_Kp_ZO, Pos_Kp_NS, Pos_Kp_NS, Pos_Kp_NM, Pos_Kp_NM},
    {Pos_Kp_PS, Pos_Kp_ZO, Pos_Kp_NS, Pos_Kp_NM, Pos_Kp_NM, Pos_Kp_NM, Pos_Kp_NB},
    {Pos_Kp_ZO, Pos_Kp_ZO, Pos_Kp_NM, Pos_Kp_NM, Pos_Kp_NM, Pos_Kp_NB, Pos_Kp_NB}
};

float Table_I[7][7]={{Ki_NB	,Ki_NB	,Ki_NM	,Ki_NM	,Ki_NS	,Ki_ZO	,Ki_ZO},
										 {Ki_NB	,Ki_NB	,Ki_NM	,Ki_NS	,Ki_NS	,Ki_ZO	,Ki_ZO},
										 {Ki_NB	,Ki_NM	,Ki_NS	,Ki_NS	,Ki_ZO	,Ki_PS	,Ki_PS},
										 {Ki_NM	,Ki_NM	,Ki_NS	,Ki_ZO	,Ki_PS	,Ki_PM	,Ki_PM},
										 {Ki_NM	,Ki_NS	,Ki_ZO	,Ki_PS	,Ki_PS	,Ki_PM	,Ki_PB},		
										 {Ki_ZO	,Ki_ZO	,Ki_PS	,Ki_PS	,Ki_PM	,Ki_PB	,Ki_PB},
										 {Ki_ZO	,Ki_ZO	,Ki_PS	,Ki_PM	,Ki_PM	,Ki_PB	,Ki_PB}};

float Table_D[7][7]={{Kd_PS	,Kd_NS	,Kd_NB	,Kd_NB	,Kd_NB	,Kd_NM	,Kd_PS},
										 {Kd_PS	,Kd_NS	,Kd_NM	,Kd_NM	,Kd_NM	,Kd_NS	,Kd_ZO},
										 {Kd_ZO	,Kd_NS	,Kd_NM	,Kd_NM	,Kd_NM	,Kd_NS	,Kd_ZO},
										 {Kd_ZO	,Kd_NS	,Kd_NS	,Kd_NS	,Kd_NS	,Kd_NS	,Kd_ZO},
										 {Kd_ZO	,Kd_ZO	,Kd_ZO	,Kd_ZO	,Kd_ZO	,Kd_ZO	,Kd_ZO},		
										 {Kd_PB	,Kd_NS	,Kd_PS	,Kd_PS	,Kd_PS	,Kd_PS	,Kd_PB},
										 {Kd_PB	,Kd_PM	,Kd_PM	,Kd_PM	,Kd_PM	,Kd_PS	,Kd_PB}};

float Normalization(float Data,float MAX_LIMIT)
{
	if(Data>0&&Data>MAX_LIMIT)
			return 99;
	if(Data<0&&(-Data)>MAX_LIMIT)
			return -99;
	
	return Data/MAX_LIMIT*99.0;
	
}										 
float LinearQuantization(float data,int *Area,float *Slave)
{
	float Temp=0;

	if(data>=0)
	{

		Temp =data/33.333;
		
		*Area =3+(int)Temp;
		
		*Slave =1-(Temp-((*Area)-3));
		
//		printf("data %.4f\n",data);
//		printf("Temp %.4f\n",Temp);
//		printf("Area %d\n",*Area);
//		printf("Slave %.4f\n",*Slave);
	}
	if(data<0)
	{
		
		data=-data;
		Temp =data/33.333;
		*Area =2-(int)(Temp);
		*Slave =1-(1-(Temp+((*Area)-2)));
//		printf("data %.4f\n",-data);
//		printf("Temp %.4f\n",Temp);
//		printf("Area %d\n",*Area);
//		printf("Slave %.4f\n",*Slave);
	}
	
//	printf("_______________\n");
}

float De_Fuzzy(float Line_Data,float Row_Data,float Table[7][7]) 
{
		if(Line_Data>99)
			Line_Data =99;
		if(Line_Data<-99)
			Line_Data =-99;	
		if(Row_Data>99)
			Row_Data =99;
		if(Row_Data<-99)
			Row_Data =-99;
		float K =0,M_L1,M_L2,M_R1,M_R2;
		float FA,FB,FC,FD;
		int 	Line_Area;
		float Line_Slave;
		LinearQuantization(Line_Data,&Line_Area,&Line_Slave);
		M_L1 =Line_Slave;
		M_L2 =1-Line_Slave;

		int 	Row_Area;
		float Row_Slave;
		LinearQuantization(Row_Data,&Row_Area,&Row_Slave);
		M_R1 =Row_Slave;
		M_R2 =1-Row_Slave;
	
		FA =Table[Line_Area][Row_Area]	;	FB =Table[Line_Area+1][Row_Area];
		FC =Table[Line_Area+1][Row_Area];	FD =Table[Line_Area+1][Row_Area+1];
		K =M_R1*(M_L1*FA+M_L2*FC)+M_R2*(M_L1*FB+M_L2*FD);
		//printf("K %.4f\n",K);
	return K;
}
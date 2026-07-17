																						   #include<string.h>
#include"fun.h"
int verify_format(u8 *msg,u8 *Author_num)
{
  if(strstr((s8*)msg,(s8*)Author_num))
  {
   	if((strstr((s8*)msg,"1212D"))&& (strstr((s8*)msg,".")))  
	{
   			return 1;
   	}
   	else if((strstr((s8*)msg,"1212M"))&& (strstr((s8*)msg,".")))
   	{
   			return 2;
   	}
   	else
   	{
            return 3;
   	}
  }
  else
   return 4;
   		   
}
void extract_content(u8 *msg1,u8 *output)
{
    u32 i,j=0;
	s8*msg=NULL;
	memset(output,'\0',400);
  	msg=strstr((s8*)msg1,"1212D");
	for(i=3;msg[i]!='.';i++)
	{
	   if(i<5)
	    output[j++]=' ';
	   else if(msg[i]=='\f' || msg[i]=='\n' || msg[i]=='\r' || msg[i]=='\t'|| msg[i]==' ')
	      {
		  output[j++]=' ';
		  }
	   else
		output[j++]=msg[i];
	}
	output[j++]=' ';
	output[j++]=' ';
	output[j++]=' ';
	output[j++]=' ';
	output[j]='\0';
}
void extract_num(u8 *msg1,u8 *num)
{
    u32 i,j=0;
	s8*msg=(s8*)msg1;
	msg=strstr((s8*)msg1,"1212M");
	for(i=5;msg[i]!='.';i++)
	{
		num[j++]=msg[i];
	}
	num[j]='\0';
}
void Invalid_msg(u8*msg,u8*invalid_msg)
{
   u32 newline=0,i=0,j=0;
   s8*ptr=NULL;
   ptr=(s8*)msg;
   while(1)
   {
     ptr=strchr(ptr,'\n');
	 ptr++;
	 newline++;
	 if(newline==2)
	     break;  
   }
     i=ptr-(s8*)msg;
     for(;msg[i]!=0x0D;i++)
     {
    	invalid_msg[j++]=msg[i];
     }
   	   invalid_msg[j]='\0';
}
void Invalid_num(u8*msg,u8*invalid_msg)
{
   s8*ptr=NULL;
   u32 i;
   ptr=(s8*)msg;
   ptr=strstr((s8*)msg,"UNREAD");
   ptr=ptr+11;


   for(i=0;i<10;i++)
   {
     invalid_msg[i]=ptr[i];
   }
	invalid_msg[i]='\0';
}
int check(char *a){
    int c=0;
     while(*a){
		 a=a+1;
	  c++;
	 }
     if(c<=150)
	      return 0;
	   else 
	   return 1;
}

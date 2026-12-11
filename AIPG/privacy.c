#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/*
	Masks an 'item'(num) in 'text' utilizing a 'Mask' character.
	Avoids masking non-alphanumerical characters, such as '(' or '-'.
*/
char* maskItem(char* text , char* num, char Mask)
{
	char numMask= Mask;
	char* tText=text;
	for(int i=0;i<strlen(tText)||text[i]=='\0';i++)
	{
		int Equality=0;

		for(int x=0;x<strlen(num)-1;x++)
		{
			int tTextCharASCII=tolower(tText[i+x]);
			int numCharASCII=tolower(num[x]);

			if((isalnum(tTextCharASCII)==0)||(tTextCharASCII==numCharASCII))
			{
				Equality=1;
			}
			else
			{
				Equality=0;
				x+=strlen(num);
			}
		}
		if(Equality)
		{
			for(int x=0;x<strlen(num)-1;x++)
			{
				if(isalnum(tText[i+x]))
				{
					tText[i+x]= numMask;
				}
			}
			i+=strlen(num)-1;
			Equality=0;
		}
		else
		{
			tText[i]=text[i];
		}
	}

	tText[strlen(tText)+1]='\0';

	return tText;
}

/*
	restores char* text, based off of an item,
	and the token that the item is masked with.
*/
char* restorePrompt(char* text,char* num,char token)
{

	char* result= text;
	
	for(int i=0;i<strlen(result)||text[i]=='\0';i++)
	{
		if(result[i]==token)
		{	
			int iterator=0;
			while(iterator<strlen(num)-1)
			{
				result[i+iterator]=num[iterator];
				iterator++;
			}
			i+=strlen(num)-1;
		}
	}

	result[strlen(result)]='\0';

	return result;
}

/*
	Compares two strings, strA and strB,
	returns 1 if strB is found at any point in strA,
	returns 0 if strB is not found in strA.
*/
int compare(char* strA, char* strB)
{
	char* tempA;
	char* tempB=strB;

	for(int i=0;i<strlen(strA);i++)
	{
		tempA=strA;
		for(int x=0;x<strlen(strB);x++)
		{
			if((*tempA)==(*tempB))
			{
				tempA++;
				tempB++;
				if(x==strlen(strB)-2)
				{
					return 1;
				}
			}
			else
			{
				tempB=strB;
				x+=strlen(strB);
			}
		}
		strA++;
	}
	return 0;
}

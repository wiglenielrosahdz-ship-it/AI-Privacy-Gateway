#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "PRIVACY_H"
#include <time.h>
#include <threads.h>
#include <unistd.h>
#include <sys/wait.h>


int main()
{
	char input[1000];
	struct timespec pauses={ .tv_sec=0, .tv_nsec=0 };
	int iteratorVar=0;

	const int maxMappingSize=10;
	char item[maxMappingSize][101];
	char token[] = {'#','*','&',
			'?','%','^',
		      	'~','/','<',
			'+','\0'};

	
	//This is the user's initial prompt 
	printf("----------Please enter AI prompt to mask personal information----------\n");
	printf("(No more than 1000 characters)\n\n");
	printf("Your prompt is:\n");
	fgets(input, sizeof(input),stdin);

	pauses.tv_nsec=200000000;
	thrd_sleep(&pauses,NULL);
	pauses.tv_nsec=0;

	printf("\nCharacter Count: %d \n\n", (int) strlen(input)-1);

////////////////////////////////////////////////////////Tracking the items the user wants to mask////////////////////////////////////////////////////

	for(int i=0;i<maxMappingSize;i++)
	{

		pauses.tv_sec=1;
		thrd_sleep(&pauses,NULL);
		pauses.tv_sec=0;

		printf("----------Please input items to be masked in the prompt and Press ENTER----------\n");
		printf("                        Input CTRL+x to finish masking\n");
		printf("(Max 100 characters per item)\n");
		printf("***Ensure the items you mask are the same as they appear in your prompt.***\n");
		if(!iteratorVar)	
		printf("(Maximum of %d items can be masked)\n\n",maxMappingSize);

		
		fgets(item[i],sizeof(item[i]),stdin);
		if(strcmp(item[i],"\x18\n")==0)
		{
			i+=maxMappingSize+1;
		}
		else
		{
/*------------------Checking for duplicates------------------------*/

			int duplicateFlag=0;

			for(int x=0;x<iteratorVar;x++)
			{
				if((strlen(item[iteratorVar]))>=(strlen(item[x])))
				{
					duplicateFlag = compare(item[iteratorVar],item[x]);
					if(duplicateFlag)
					{
						x+=iteratorVar+1;
						strcpy(item[iteratorVar],"");
					}
				}
				else 
				{
					duplicateFlag= compare(item[x],item[iteratorVar]);	
					if(duplicateFlag)
					{
						x+=iteratorVar+1;
						strcpy(item[iteratorVar],"");
					}
				}
			}
			printf("(%d items remaining)\n",maxMappingSize-1-iteratorVar);

			pauses.tv_nsec=750000000;
			thrd_sleep(&pauses,NULL);
			pauses.tv_nsec=0;

			if(duplicateFlag)
			{
				printf("This item contains a duplicate of another.\nPlease Try Again. \n");
				i--;
			}
			else
			{
				printf("\nThis item has been masked with the %c characer.\n"
				,token[i]);
				iteratorVar++;
			}
			printf("Press Enter to Proceed\n");
			while((getchar())!='\n');
		}
	}
	pauses.tv_sec=1;
	thrd_sleep(&pauses,NULL);
	pauses.tv_sec=0;

///////////////////////////////////////////Returning the user's masked prompt/////////////////////////////////////////////

	printf("\nHere's your alterred prompt!\n");
	
	char* modded=input;
	char* temp=input;

	for(int i=0;(i<=iteratorVar);i++)
	{
		modded=maskItem(temp,item[i],token[i]);
		temp=modded;
	}
	printf("%s\n",temp);

//////////////////////////////////////////Sending the user's masked prompt to chatgpt////////////////////////////////////////////////////////

		pauses.tv_sec=2;
		pauses.tv_nsec=500000000;
		thrd_sleep(&pauses,NULL);
		pauses.tv_sec=0;
		pauses.tv_nsec=0;

		printf("**Do Not interact with the screen while the system is working.**\n");
		printf("**If your browser asks to close itself, you may choose to close it and return to the program.**\n");
		thrd_sleep(&pauses,NULL);

//------------------Opening Chatgpt--------------//

	char command[33]= "xdg-open https:";
	strcat(command,"/");
	strcat(command,"/");
	strcat(command,"chatgpt.com/");
	system(command);
	

	pauses.tv_sec=10;
	thrd_sleep(&pauses,NULL);
	pauses.tv_sec=0;


//-------------typing the user's prompt into the chat bot------------//

	pid_t pid=fork();
	if(pid<0)
	{
		perror("fork");
		printf("perror fork\n");
		exit(1);
	}
	if(pid==0)
	{
		char* args[] = {"xdotool","type","--clearmodifiers","--",temp,NULL};
		execvp(args[0],args);
		perror("execvp");
		_exit(1);
	}
	int status;
	waitpid(pid,&status,0);


	pauses.tv_sec=2;
	pauses.tv_nsec=100000000;
	
	for(int i=0;i<strlen(input);i+=100)
		thrd_sleep(&pauses,NULL);

//------------------Ensuring the chatbot understands that the tokens must remain---------------//

	system("xdotool type --clear '. Ensure the tokens are preserved in the final output.'");

	for(int i=0;i<strlen(input);i+=100)
		thrd_sleep(&pauses,NULL);
	system("xdotool key --clearmodifiers Return");

	pauses.tv_nsec=500000000;

	for(int i=0;i<strlen(input);i+=90)
	{
		thrd_sleep(&pauses,NULL);
	}
	pauses.tv_sec=0;

//////////////////////////////////////////Obtaining chatgpt's output//////////////////////////////////////	
	
	system("xdotool mousemove 250 250");

	system("xdotool click --clearmodifiers 1");
	thrd_sleep(&pauses,NULL);

	system("printf '' | xclip -selection clipboard");
	thrd_sleep(&pauses,NULL);

	system("xdotool key --clearmodifiers ctrl+a");
	thrd_sleep(&pauses,NULL);

	system("xdotool key --clearmodifiers ctrl+c");
	thrd_sleep(&pauses,NULL);

	system("xdotool key --clearmodifiers ctrl+q");
	thrd_sleep(&pauses,NULL);

/////////////////////////////Parsing Chatgpt's output and preparing it for restoring//////////////////////////////

	FILE* cbout = popen("xclip -selection clipboard -o","r");
	if(cbout==NULL)
	{
		printf("CBOUT memory allocation error.\n Ending program...");
		return 0;
	}

	char buffer[2];
	char* output=malloc(sizeof(char)*100);

	if(output==NULL)
	{
		printf("Output memory allocation error.\n Ending program...");
		free(output);
		pclose(cbout);
		return 1;
	}
	int i=0;
//---------------Copying over ChatGPT's response from into a variable-------------------// 

	while(fgets(buffer,2,cbout)!=NULL)
	{
		output[i]=buffer[0];
		char* temptwo = realloc(output,sizeof(output)+3);
		if(temptwo == NULL)
		{
			printf("temp error. Ending program...\n");
		}
		output=temptwo;
		i++;
	}

////////////////////////////////Restoring Tokens ChatGPT's output/////////////////////////////////

	char* final=output;
	//char* fordelete=output;
	for(int i=0;i<iteratorVar;i++)
	{
		output=restorePrompt(final,item[i],token[i]);
		final=output;
	}

////////////////////////////Routing the restored output, into an output file////////////////////////

	FILE* routedout=fopen("Output.txt","w");
	if(routedout==NULL)
	{
		printf("Routing error. Ending program...\n");
		return 1;
	}
	fprintf(routedout,"%s",final);
//------------Clean Up---------//

	free(output);

	printf("End Of Program\n");
	system("xdg-open Output.txt");
	return 0;
}


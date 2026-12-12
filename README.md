This is meant to be an AI Privacy gateway, to gate AI from receiving sensitive information. Mainly, for payment confirmation Emails which can come in any format, but I have chosen this sort of format as a start:

Draft an email about transaction 35, to John doe, with payment method 1234567890.

name, transaction number, payment method, are the sensitive information that exists in this format. However, this is not all personal information which could be included in such an Email, meaning that there is a need for upscale, but for now this is a start.

User: individuals or companies which handle transactions, or utilize A.I to confirm transactions, these companies are also in charge of ensuring that their consumer information isn’t leaked.

Planned Data flow: Numbered in steps:

    1. User Input: This is the user’s input, which is local to their machine.
    2. Privacy gateway: This is the program which will encode the prompt and prepare it for it to be sent to A.I, this is also local to the machine, but can be expanded to include a data transfer.
    3. A.I prompt: This is when we place the prompt into the A.I to draw an output. This is a data transfer from your local machine, to the A.I
    4. Privacy Gateway: local: Once we get an output, we use the privacy gateway to decode information, except maybe the payment method, contained within an email. Local to the machine
    5. Output: local: This is the translated version of the output which will be given back to the original user.

Language used to code this program. The language used for these files and this program is C.


The Tech_Spike folder is a brief Idea, of what I'm going to be making through the whole year. 
It's brief, but the expectation is that it will need to be expanded into the full project later in the year.
It can serve as a temporary idea of how to get started.

///Added October 24th///

The AIPG folder is the real deal of the project, It is not finished, but the main pipes (masking and restoring) 
of the entire pipeline, are close to done (not perfect, but functional).
It serves as the foundation for this entire project and leaves only one main key part, which is inputting and
receiving the solution from AI.

Essentially:
steps 1,2,4,5 of the data flow are done, or near done, it's just step 3, and the connections to 3 that need to be finished.

///Added November 25th///

The AIPG folder has been refined to fix many of the different bugs I discovered or came up with, as well as has now implemented duplicate management.
The program now handles duplicates in a graceful manner that essentially declines duplicates and permits you to re-enter input.
I had found tons of bugs, and have fixed, hopefully all of them.

You are allowed up to 10 inputs, this number can be increased, but I do not recommend, since I believe the program has a
time complexity of O(n^4) due to the newly implemented method of finding duplicates. You can have up to 100 inputs before it 
becomes any sort of issue with time, and I don't imagine that it will be.

Future Plans:
Steps 1,2, and 5 are completely finished, it is now a matter of integrating AI prompts into 3 and 4, which I should hopefully have done before the end of this weekend. The main problem is that I'm not sure if there's a package in C for dealing with ChatGPT, but we'll see. Thas led to me having the idea of using a second programming language, like JavaScript (JSON files) to send information to chatGPT, but we'll see. 

You may see there's an Output.txt file in AIPG now, this may be part of the future in regards to sending information to ChatGPT, but we'll see.

///Added December 11th///

The AIPG folder has been updated to match a more up-to-date version of the file, which is functional, but not finalized. A large portion of the main bugs which prevent functioning are fixed, but there are some slight logic issues, particularly pertaining time, I would like for the system to work faster, and that is the main issue of the way that I designed this system. Since it based on system calls and xdotool key presses, it winds up being pretty slow. Matter of fact, the program is inconsistent at times, not with its logic so much as with its timing.

The way that it works is that it opens ChatGPT in your default browser, waits for it to load (which is the main issue), then does its system commands inside of the webpage. Outside of the browser (at least on linux), there is no way to sort of "flag" whether a webpage has fully loaded and its components are available for use, so I put a set timer. This is a problem that depends entirely on how the machine is running at a given moment, which makes it unreliable. Even on the virtual machine which I used to run this program, it failed at times because of this issue. 

I also feel that this program shouldn't "hijack" the user's control, or require them to relinquish it, to function which is the main reason for moving away from system calls and system commands. Therefore I think there are a few improvements which I would make in the future, given the time.

Firstly, integrating ChatGPT's API into this project would work wonders, although I didn't have time to integrate it this time around. This a huge step in moving away from making system calls. This includes running ChatGPT in the background, granting the program's masked prompt to it, and retrieving the completed output. This means that sending the prompt to and receiving it back from ChatGPT, should be in the background (which it's not as you will see when running the project). 

This API could also allow for a more concrete output validation than the one that I have, which is practically none. I have a line which directs the A.I in the right direction, in regards to what it outputs, but it doesn't validate the output exactly, it just brings it in the right ballpark. It is very dependent on context, which means when it doesn't have any, it will probably fail and return something incorrect. I could initially start with a manual system which asks the user to state whether the output is valid. From there, there are a few ways I could go. I could either automate the process (tell ChatGPT
what's wrong with the output, and have the program validate it), prevent the process (adding enough context and information to compensate for a potential lack of info, railroading the AI to the answer using the prompt), or make it manual(requiring the user to validate the prompt, and explain why its wrong). 

The manual implementation probably yields the most accuracy, but also requires the most effort from the user, which is less desirable. I believe a combination of any of these three may present the best solution, and yield greater accuracy than each individually. Implementing all three I feel would be the most intensive approach, but it could yield a near perfect output, at the same time do we want perfect output every time but very intensively, if we can have good enough output 90% of the time pretty cheaply. At that point it would require an in-depth analysis of the resource cost of all three methods in relation to its level of success, as well as the same analysis for every combination of algorithms, which is a long project, although it could yield a program that could upscale into something way larger. 

Something to definitely consider for the future.  


TLDR;

I would like to implement ChatGPT's API and move away from system calls in order to make the whole process of generating AI output and validating it more seamless and in the background.



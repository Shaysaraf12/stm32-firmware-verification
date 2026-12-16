/* Test agent: collects characters into a command line and answers it */
#ifndef CMD_H
#define CMD_H

/* Feed one received character; a full line ('\r' or '\n') is processed as a command */
void cmd_feed(char c);

#endif /* CMD_H */

#include "../include/parser.h"
#include <string.h>
#include <stdio.h>


int parse_log_line(const char *line , LogEntry * entry){
    
    if(!line || !entry){
        return -1 ; 
    }

    memset(entry , 0 ,sizeof(LogEntry) ) ;

    if(strlen(line)<20)  return -1 ;



    strncpy(entry->timestamp , line , 19) ;
    entry->timestamp[19] = '\0' ;

    const char *level_start = line + 20 ;


    if(strncmp(level_start , "INFO" , 4) == 0 ){
        entry->level = LOG_LEVEL_INFO ;
        level_start += 5 ;

    }
    else if(strncmp(level_start , "WARN" , 4 ) == 0 ){
        entry->level = LOG_LEVEL_WARN ;
        level_start += 5 ;
    }
    else if(strncmp(level_start , "ERROR" , 5 ) == 0 ){
         entry->level = LOG_LEVEL_ERROR ;
        level_start += 6 ;
    }
    else{
         entry->level = LOG_LEVEL_UNKNOWN ;
        return -1 ;
    }



    strncpy(entry->message , level_start , MAX_MESSAGE_LEN -1) ;

    size_t len = strlen(entry->message) ;
    if(len>0 && entry->message[len-1] == '\n'){
        entry->message[len-1] ='\0' ;
    }



    return 0 ;
}






    /*
    memset is a function used to fill a block of memory with a specific value.
    void *memset(void *ptr, int value, size_t num);


    strncpy is used to copy a string from source → destination with a limit on size.
    char *strncpy(char *dest, const char *src, size_t n);


    strncmp is used to compare two strings up to n characters.

    */

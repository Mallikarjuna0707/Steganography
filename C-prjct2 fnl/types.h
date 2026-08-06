#ifndef TYPES_H
#define TYPES_H

/*User defined types*/
typedef unsigned int uint;

/*Status will be used in the function return type*/
typedef enum
{
    e_success,
    e_failure
}Status;

/*Operationtype will be used to find which operation*/
typedef enum
{
    e_encode,
    e_decode,
    e_help,
    e_unsupported
}OperationType;
#endif
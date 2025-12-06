#ifndef SECURITY_H
#define SECURITY_H

#define keyEnkripsi 0x5A

#include <stdint.h>
#include "boolean.h"

extern boolean hashingEnabled;
extern boolean encryptEnabled;



// hashing

unsigned long long hashPassword(const char *password);

void hashPasswordToString(const char *password, char* hasil, int ukuranHasil);

boolean verifyPassword(const char *input, const char *simpanan, boolean enableHashing);

// enkripsi 

void xorCipherBuffer(char *buffer, long len);

void xorCipherString(char *string);

boolean enkripsiFile(char* filename);

boolean dekripsiFile(char* filename);

// control

void initSecurity();

boolean loadSecurityMetadata(const char* folder);

boolean saveSecurityMetadata(const char* folder);

#endif
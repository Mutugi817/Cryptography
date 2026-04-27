#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT 1024

// Function prototypes
void removeNewline(char* str);
void caesarCipher(char* text, int key, int encrypt);
void vigenereCipher(char* text, const char* key, int encrypt);
void atbashCipher(char* text);

int main() {
    int choice;
    char text[MAX_TEXT];
    char keyStr[MAX_TEXT];
    int keyInt;
    int operation;

    while (1) {
        printf("\n--- Classic Cryptography Menu ---\n");
        printf("1. Caesar Cipher\n");
        printf("2. Vigenere Cipher\n");
        printf("3. Atbash Cipher\n");
        printf("4. Exit\n");
        printf("Choose an algorithm (1-4): ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            return 1;
        }
        getchar(); // Consume the newline left by scanf

        if (choice == 4) {
            printf("Exiting program...\n");
            break;
        }

        if (choice < 1 || choice > 4) {
            printf("Invalid choice. Please select 1-4.\n");
            continue;
        }

        printf("Enter the text: ");
        fgets(text, MAX_TEXT, stdin);
        removeNewline(text);

        if (choice == 1 || choice == 2) {
            printf("Enter 1 to Encrypt or 0 to Decrypt: ");
            scanf("%d", &operation);
            getchar(); // Consume newline
        }

        switch (choice) {
            case 1: // Caesar Cipher
                printf("Enter the shift key (integer): ");
                scanf("%d", &keyInt);
                getchar(); // Consume newline
                caesarCipher(text, keyInt, operation);
                printf("\nResult: %s\n", text);
                break;

            case 2: // Vigenere Cipher
                printf("Enter the keyword (letters only): ");
                fgets(keyStr, MAX_TEXT, stdin);
                removeNewline(keyStr);
                vigenereCipher(text, keyStr, operation);
                printf("\nResult: %s\n", text);
                break;

            case 3: // Atbash Cipher
                // Atbash encryption and decryption are the exact same process
                atbashCipher(text);
                printf("\nResult: %s\n", text);
                break;
        }
    }

    return 0;
}

// Utility to remove trailing newline from fgets
void removeNewline(char* str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

// 1. Caesar Cipher Implementation
void caesarCipher(char* text, int key, int encrypt) {
    if (!encrypt) {
        key = -key; // Reverse the shift for decryption
    }
    
    for (int i = 0; text[i] != '\0'; ++i) {
        char ch = text[i];
        if (isalpha(ch)) {
            char offset = islower(ch) ? 'a' : 'A';
            // Modulo arithmetic to handle wrap-around and negative shifts
            text[i] = (char)((((ch - offset) + key) % 26 + 26) % 26 + offset);
        }
    }
}

// 2. Vigenere Cipher Implementation
void vigenereCipher(char* text, const char* key, int encrypt) {
    int keyLen = strlen(key);
    if (keyLen == 0) return;

    for (int i = 0, j = 0; text[i] != '\0'; ++i) {
        char ch = text[i];
        if (isalpha(ch)) {
            char offset = islower(ch) ? 'a' : 'A';
            // Calculate shift based on the current letter of the keyword
            int shift = tolower(key[j % keyLen]) - 'a'; 
            
            if (!encrypt) {
                shift = -shift; // Reverse shift for decryption
            }
            
            text[i] = (char)((((ch - offset) + shift) % 26 + 26) % 26 + offset);
            j++; // Only advance the key index if an alphabetic character was processed
        }
    }
}

// 3. Atbash Cipher Implementation
void atbashCipher(char* text) {
    for (int i = 0; text[i] != '\0'; ++i) {
        char ch = text[i];
        if (isalpha(ch)) {
            char offset = islower(ch) ? 'a' : 'A';
            // Reflect the letter across the alphabet (A <-> Z, B <-> Y, etc.)
            text[i] = (char)(offset + ('Z' - 'A') - (ch - offset));
        }
    }
}
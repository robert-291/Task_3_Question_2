#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Maximum number of currencies supported
#define MAX_CURRENCIES 3
#define MAX_CURRENCY_LEN 4
#define LOCAL_CURRENCY "AED"

// Structure to store exchange rates for a currency
typedef struct {
    char code[MAX_CURRENCY_LEN];  // Currency code (e.g. "USD", "EUR")
    float buyRate;                 // Rate for buying foreign currency
    float sellRate;                // Rate for selling foreign currency
} Currency;

// Function prototype
void curr_change(float amCur1, float amMax, float excRate, float *amCur2, float *leftOver);

// Function to validate currency amount input
int validateAmount(float amount) {
    if (amount <= 0) {
        printf("Error: Amount must be positive.\n");
        return 0;
    }
    return 1;
}

// Function to validate currency code
int validateCurrency(char *code) {
    if (strlen(code) != 3) {
        printf("Error: Currency code must be 3 characters.\n");
        return 0;
    }
    
    // Convert to uppercase
    for (int i = 0; i < 3; i++) {
        code[i] = toupper(code[i]);
        if (!isalpha(code[i])) {
            printf("Error: Currency code must contain only letters.\n");
            return 0;
        }
    }
    return 1;
}

// Function to find exchange rate
int findExchangeRate(Currency currencies[], int size, char *fromCurr, char *toCurr, float *rate) {
    // Check if converting from local to foreign (SELL)
    if (strcmp(fromCurr, LOCAL_CURRENCY) == 0) {
        for (int i = 0; i < size; i++) {
            if (strcmp(currencies[i].code, toCurr) == 0) {
                *rate = currencies[i].sellRate;
                return 1;
            }
        }
    }
    // Check if converting from foreign to local (BUY)
    else if (strcmp(toCurr, LOCAL_CURRENCY) == 0) {
        for (int i = 0; i < size; i++) {
            if (strcmp(currencies[i].code, fromCurr) == 0) {
                *rate = currencies[i].buyRate;
                return 1;
            }
        }
    }
    return 0; // Invalid conversion
}

// Currency exchange function
void curr_change(float amCur1, float amMax, float excRate, float *amCur2, float *leftOver) {
    // Check if amount exceeds maximum
    if (amCur1 > amMax) {
        *leftOver = amCur1 - amMax;
        *amCur2 = amMax * excRate;
    } else {
        *leftOver = 0.0;
        *amCur2 = amCur1 * excRate;
    }
}

int main() {
    // Initialize currency exchange rates
    Currency currencies[MAX_CURRENCIES] = {
        {"USD", 3.67, 3.73},   // Buy AED->USD, Sell USD->AED
        {"EUR", 3.95, 4.02},   // Buy AED->EUR, Sell EUR->AED
        {"GBP", 4.65, 4.73}    // Buy AED->GBP, Sell GBP->AED
    };
    
    float maxExchangeAmount = 15000.0; // Maximum in local currency (AED)
    
    // User input variables
    float amount;
    char fromCurrency[MAX_CURRENCY_LEN];
    char toCurrency[MAX_CURRENCY_LEN];
    float exchangeRate;
    float convertedAmount, leftoverAmount;
    
    printf("Currency Exchange\n\n");
    printf("Local Currency: %s\n", LOCAL_CURRENCY);
    printf("Maximum Exchange Amount: %.2f %s\n\n", maxExchangeAmount, LOCAL_CURRENCY);
    
    // Display available currencies and rates
    printf("Available Currencies and Rates:\n");
    printf("%-8s %-12s %-12s\n", "Currency", "Buy Rate", "Sell Rate");
    for (int i = 0; i < MAX_CURRENCIES; i++) {
        printf("%-8s %-12.4f %-12.4f\n", currencies[i].code, 
               currencies[i].buyRate, currencies[i].sellRate);
    }
    printf("\n");
    
    // Get amount from user
    printf("Enter amount: ");
    if (scanf("%f", &amount) != 1) {
        printf("Error: Invalid amount format.\n");
        return 1;
    }
    
    // Validate amount
    if (!validateAmount(amount)) {
        return 1;
    }
    
    // Get source currency
    printf("Enter source currency code (3 letters): ");
    scanf("%s", fromCurrency);
    
    // Validate source currency
    if (!validateCurrency(fromCurrency)) {
        return 1;
    }
    
    // Get target currency
    printf("Enter target currency code (3 letters): ");
    scanf("%s", toCurrency);
    
    // Validate target currency
    if (!validateCurrency(toCurrency)) {
        return 1;
    }
    
    // Check if source and target are the same
    if (strcmp(fromCurrency, toCurrency) == 0) {
        printf("Error: Source and target currencies must be different.\n");
        return 1;
    }
    
    // Find exchange rate
    if (!findExchangeRate(currencies, MAX_CURRENCIES, fromCurrency, toCurrency, &exchangeRate)) {
        printf("Error: Exchange not supported. Exchanges only between %s and international currencies.\n", 
               LOCAL_CURRENCY);
        return 1;
    }
    
    // Calculate amount in local currency for cap checking
    float amountInLocal;
    if (strcmp(fromCurrency, LOCAL_CURRENCY) == 0) {
        amountInLocal = amount;
    } else {
        amountInLocal = amount * exchangeRate;
    }
    
    // Perform currency exchange
    curr_change(amountInLocal, maxExchangeAmount, exchangeRate, &convertedAmount, &leftoverAmount);
    
    // Display results
    printf("\nTransaction Summary \n");
    printf("Exchange Rate: %.4f\n", exchangeRate);
    printf("Converted Amount: %.2f %s\n", convertedAmount, toCurrency);
    printf("Leftover Amount: %.2f %s\n", leftoverAmount, fromCurrency);
    printf("Bank Transaction Cap: %.2f %s\n", maxExchangeAmount, LOCAL_CURRENCY);

    if (leftoverAmount > 0) 
	{
    printf("\nNote: Transaction exceeded maximum limit. Remaining amount returned.\n");
    }
    
    return 0;
}

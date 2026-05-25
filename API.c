#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <math.h>
#include "cJSON.h"

struct MemoryStruct
{
    char *memory;
    size_t size;
};

static size_t WriteMemoryCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    size_t realsize = size * nmemb;
    struct MemoryStruct *mem = (struct MemoryStruct *)userp;
    char *ptr = realloc(mem->memory, mem->size + realsize + 1);
    if (!ptr)
        return 0;
    mem->memory = ptr;
    memcpy(&(mem->memory[mem->size]), contents, realsize);
    mem->size += realsize;
    mem->memory[mem->size] = 0;
    return realsize;
}

double *get_open_prices(const char *symbol, const char *interval, const char *range, int *count_out)
{
    CURL *curl_handle;
    struct MemoryStruct chunk = {malloc(1), 0};
    char url[256];
    double *prices = NULL;

    sprintf(url, "https://query1.finance.yahoo.com/v8/finance/chart/%s?interval=%s&range=%s", symbol, interval, range);
    curl_handle = curl_easy_init();

    curl_easy_setopt(curl_handle, CURLOPT_URL, url);
    curl_easy_setopt(curl_handle, CURLOPT_WRITEFUNCTION, WriteMemoryCallback);
    curl_easy_setopt(curl_handle, CURLOPT_WRITEDATA, (void *)&chunk);
    curl_easy_setopt(curl_handle, CURLOPT_USERAGENT, "libcurl-agent/1.0");

    if (curl_easy_perform(curl_handle) == CURLE_OK)
    {
        cJSON *json = cJSON_Parse(chunk.memory);
        cJSON *result = cJSON_GetArrayItem(cJSON_GetObjectItem(cJSON_GetObjectItem(json, "chart"), "result"), 0);
        cJSON *quote = cJSON_GetArrayItem(cJSON_GetObjectItem(cJSON_GetObjectItem(result, "indicators"), "quote"), 0);
        cJSON *open_prices = cJSON_GetObjectItem(quote, "open");

        *count_out = cJSON_GetArraySize(open_prices);
        prices = malloc((*count_out) * sizeof(double));

        for (int i = 0; i < *count_out; i++)
        {
            cJSON *val = cJSON_GetArrayItem(open_prices, i);
            prices[i] = cJSON_IsNumber(val) ? val->valuedouble : -1.0;
        }
        cJSON_Delete(json);
    }

    curl_easy_cleanup(curl_handle);
    free(chunk.memory);
    return prices;
}

int main()
{

    int n = 0; // nr preturi primite
    double *preturi = get_open_prices("AAPL", "1d", "1mo", &n);

    if (preturi == NULL || n < 2)
    {
        printf("Nu s au luat datele\n");
        return 1;
    }
    int nr_randamente = n - 1;
    double *r = malloc(nr_randamente * sizeof(double));

    for (int i = 0; i < nr_randamente; i++) // cat la % a cres/scazut fata de ziua ant

    {
        r[i] = (preturi[i + 1] - preturi[i]) / preturi[i]; // form task1 randament
        double medie = 0.0;
        for (int j = 0; j < nr_randamente; j++)
            medie = medie + r[j];
        medie = medie / nr_randamente;

        double volatilitate = 0.0;
        for (int i = 0; i < nr_randamente; i++)
        {
            volatilitate = volatilitate + (r[i] - medie) * (r[i] - medie);
            volatilitate = sqrt(volatilitate / nr_randamente);
        }

        double sharpe_ratio = medie / volatilitate;

        printf("%.3f\n", (medie * 1000.0) / 1000.0);
        printf("%.3f\n", (volatilitate * 1000.0) / 1000.0);
        printf("%.3f\n", (sharpe_ratio * 1000.0) / 1000.0);
    }

    free(r);
    free(preturi);
    return 0;
}
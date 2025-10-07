/*
 * <кодировка символов>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </кодировка символов>
 *
 * <сводка>
 *   EcoLab1
 * </сводка>
 *
 * <описание>
 *   Данный исходный файл является точкой входа
 * </описание>
 *
 * <автор>
 *   Copyright (c) 2018 Vladimir Bashev. All rights reserved.
 * </автор>
 *
 */


/* Eco OS */
#include "IEcoSystem1.h"
#include "IdEcoMemoryManager1.h"
#include "IdEcoInterfaceBus1.h"
#include "IdEcoFileSystemManagement1.h"
#include "IdEcoLab1.h"
#include <stdlib.h>
#include <time.h>

/*
 *
 * <сводка>
 *   Функция проверки отсортированности массива
 * </сводка>
 *
 * <описание>
 *   Проверяет, что массив отсортирован по возрастанию
 * </описание>
 *
 */
int isSorted(int arr[], int n) {
    int i;
    for (i = 0; i < n - 1; i++) {
        if (arr[i] > arr[i + 1]) {
            return 0;
        }
    }
    return 1;
}

/*
 *
 * <сводка>
 *   Функция генерации случайного массива
 * </сводка>
 *
 * <описание>
 *   Генерирует массив случайных чисел заданного размера
 * </описание>
 *
 */
void generateRandomArray(int arr[], int n, int min_val, int max_val) {
    int i;
    for (i = 0; i < n; i++) {
        arr[i] = min_val + rand() % (max_val - min_val + 1);
    }
}

/*
 *
 * <сводка>
 *   Функция копирования массива
 * </сводка>
 *
 * <описание>
 *   Создает копию массива
 * </описание>
 *
 */
void copyArray(int dest[], int src[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        dest[i] = src[i];
    }
}

/*
 *
 * <сводка>
 *   Функция массового тестирования
 * </сводка>
 *
 * <описание>
 *   Тестирует сортировку на 1000 случайных массивах
 * </описание>
 *
 */
void massTestHeapSort(IEcoLab1* pIEcoLab1, IEcoMemoryAllocator1* pIMem) {
    int test_count = 1000;
    int success_count = 0;
    int fail_count = 0;
    int i, j;
    clock_t start_time, end_time;
    double total_time = 0.0;
    
    /* Different array sizes for testing */
    int sizes[] = {10, 50, 100, 200, 500};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);
    
    /* Initialize random number generator */
    srand((unsigned int)time(NULL));
    
    printf("=========================================\n");
    printf("MASS TESTING (1000 arrays)\n");
    printf("=========================================\n\n");
    
    start_time = clock();
    
    for (i = 0; i < test_count; i++) {
        /* Select random array size */
        int size_index = rand() % num_sizes;
        int n = sizes[size_index];
        
        /* Allocate memory for original and test arrays */
        int* original_arr = (int*)pIMem->pVTbl->Alloc(pIMem, n * sizeof(int));
        int* test_arr = (int*)pIMem->pVTbl->Alloc(pIMem, n * sizeof(int));
        
        if (original_arr == NULL || test_arr == NULL) {
            printf("Memory allocation error for test %d\n", i + 1);
            continue;
        }
        
        /* Generate random array */
        generateRandomArray(original_arr, n, -1000, 1000);
        
        /* Copy array for testing */
        copyArray(test_arr, original_arr, n);
        
        /* Sort array */
        pIEcoLab1->pVTbl->qsort(pIEcoLab1, test_arr, n);
        
        /* Check result */
        if (isSorted(test_arr, n)) {
            success_count++;
        } else {
            fail_count++;
            /* Output information about failed test */
            if (fail_count <= 10) { /* Limit output to first 10 errors */
                printf("TEST %d FAILED (size: %d)\n", i + 1, n);
                printf("Original array: ");
                for (j = 0; j < (n < 20 ? n : 20); j++) {
                    printf("%d ", original_arr[j]);
                }
                if (n >= 20) printf("...");
                printf("\n");
                
                printf("Result: ");
                for (j = 0; j < (n < 20 ? n : 20); j++) {
                    printf("%d ", test_arr[j]);
                }
                if (n >= 20) printf("...");
                printf("\n\n");
            }
        }
        
        /* Free memory */
        pIMem->pVTbl->Free(pIMem, original_arr);
        pIMem->pVTbl->Free(pIMem, test_arr);
        
        /* Progress bar */
        if ((i + 1) % 100 == 0) {
            printf("Tests completed: %d/%d\n", i + 1, test_count);
        }
    }
    
    end_time = clock();
    total_time = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    
    printf("\n=========================================\n");
    printf("MASS TESTING RESULTS\n");
    printf("=========================================\n");
    printf("Total tests: %d\n", test_count);
    printf("Successful: %d (%.1f%%)\n", success_count, (double)success_count / test_count * 100);
    printf("Failed: %d (%.1f%%)\n", fail_count, (double)fail_count / test_count * 100);
    printf("Total execution time: %.2f seconds\n", total_time);
    printf("Average time per test: %.4f seconds\n", total_time / test_count);
    
    if (fail_count == 0) {
        printf("\n ALL TESTS PASSED SUCCESSFULLY!\n");
    } else {
        printf("\n Errors found in %d tests\n", fail_count);
    }
    printf("=========================================\n\n");
}

/*
 *
 * <сводка>
 *   Функция тестирования пограничных случаев
 * </сводка>
 *
 * <описание>
 *   Тестирует особые случаи массивов
 * </описание>
 *
 */
void edgeCaseTests(IEcoLab1* pIEcoLab1, IEcoMemoryAllocator1* pIMem) {
    int i;
    
    printf("=========================================\n");
    printf("EDGE CASE TESTING\n");
    printf("=========================================\n\n");
    
    /* Test 1: Very large value range */
    printf("Test 1: Large value range\n");
    {
        int arr[] = {INT_MIN, INT_MAX, 0, -1000000, 1000000};
        int n = sizeof(arr) / sizeof(arr[0]);
        
        printf("Original: [%d, %d, %d, %d, %d]\n", arr[0], arr[1], arr[2], arr[3], arr[4]);
        
        pIEcoLab1->pVTbl->qsort(pIEcoLab1, arr, n);
        
        printf("Result: [%d, %d, %d, %d, %d]\n", arr[0], arr[1], arr[2], arr[3], arr[4]);
        printf("Result: %s\n\n", isSorted(arr, n) ? "SUCCESS" : "FAILED");
    }
    
    /* Test 2: All identical elements */
    printf("Test 2: All elements identical\n");
    {
        int arr[] = {5, 5, 5, 5, 5, 5, 5};
        int n = sizeof(arr) / sizeof(arr[0]);
        
        printf("Original: ");
        for (i = 0; i < n; i++) printf("%d ", arr[i]);
        printf("\n");
        
        pIEcoLab1->pVTbl->qsort(pIEcoLab1, arr, n);
        
        printf("Result: ");
        for (i = 0; i < n; i++) printf("%d ", arr[i]);
        printf("\n");
        printf("Result: %s\n\n", isSorted(arr, n) ? "SUCCESS" : "FAILED");
    }
    
    /* Test 3: Already sorted in reverse order */
    printf("Test 3: Reverse sorted array\n");
    {
        int arr[] = {100, 90, 80, 70, 60, 50, 40, 30, 20, 10, 0};
        int n = sizeof(arr) / sizeof(arr[0]);
        
        printf("Original: ");
        for (i = 0; i < n; i++) printf("%d ", arr[i]);
        printf("\n");
        
        pIEcoLab1->pVTbl->qsort(pIEcoLab1, arr, n);
        
        printf("Result: ");
        for (i = 0; i < n; i++) printf("%d ", arr[i]);
        printf("\n");
        printf("Result: %s\n\n", isSorted(arr, n) ? "SUCCESS" : "FAILED");
    }
}

/*
 *
 * <сводка>
 *   Функция тестирования производительности
 * </сводка>
 *
 * <описание>
 *   Тестирует производительность на больших массивах
 * </описание>
 *
 */
void performanceTest(IEcoLab1* pIEcoLab1, IEcoMemoryAllocator1* pIMem) {
    int i;
    clock_t start, end;
    double time_taken;

    int sizes[] = {1000, 5000, 10000};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);
    
    printf("=========================================\n");
    printf("PERFORMANCE TEST\n");
    printf("=========================================\n\n");
    
    for (i = 0; i < num_sizes; i++) {
        int n = sizes[i];
        int* arr = (int*)pIMem->pVTbl->Alloc(pIMem, n * sizeof(int));
        
        if (arr == NULL) {
            printf("Memory allocation error for performance test (n=%d)\n", n);
            continue;
        }
        
        generateRandomArray(arr, n, -10000, 10000);
        
        start = clock();
        pIEcoLab1->pVTbl->qsort(pIEcoLab1, arr, n);
        end = clock();
        
        time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
        
        printf("Array size: %d\n", n);
        printf("Sorting time: %.4f seconds\n", time_taken);
        printf("Verification: %s\n\n", isSorted(arr, n) ? "SUCCESS" : "FAILED");
        
        pIMem->pVTbl->Free(pIMem, arr);
    }
}

/*
 *
 * <сводка>
 *   Функция EcoMain
 * </сводка>
 *
 * <описание>
 *   Функция EcoMain - точка входа
 * </описание>
 *
 */
int16_t EcoMain(IEcoUnknown* pIUnk) {
    int16_t result = -1;
    /* System interface pointer */
    IEcoSystem1* pISys = 0;
    /* Interface bus pointer */
    IEcoInterfaceBus1* pIBus = 0;
    /* Memory allocator pointer */
    IEcoMemoryAllocator1* pIMem = 0;
    /* Test interface pointer */
    IEcoLab1* pIEcoLab1 = 0;

    /* Check and create system interface */
    if (pISys == 0) {
        result = pIUnk->pVTbl->QueryInterface(pIUnk, &GID_IEcoSystem, (void **)&pISys);
        if (result != 0 && pISys == 0) {
        /* Release system interface in case of error */
            goto Release;
        }
    }

    /* Get interface bus */
    result = pISys->pVTbl->QueryInterface(pISys, &IID_IEcoInterfaceBus1, (void **)&pIBus);
    if (result != 0 || pIBus == 0) {
        /* Release in case of error */
        goto Release;
    }
#ifdef ECO_LIB
    /* Register static component for list operations */
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoLab1, (IEcoUnknown*)GetIEcoComponentFactoryPtr_1F5DF16EE1BF43B999A434ED38FE8F3A);
    if (result != 0 ) {
        /* Release in case of error */
        goto Release;
    }
#endif
    /* Get memory management interface */
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoMemoryManager1, 0, &IID_IEcoMemoryAllocator1, (void**) &pIMem);

    /* Check */
    if (result != 0 || pIMem == 0) {
        /* Release system interface in case of error */
        goto Release;
    }

    /* Get test interface */
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoLab1, 0, &IID_IEcoLab1, (void**) &pIEcoLab1);
    if (result != 0 || pIEcoLab1 == 0) {
        /* Release interfaces in case of error */
        goto Release;
    }

    printf("=========================================\n");
    printf("COMPREHENSIVE HEAP SORT TESTING\n");
    printf("=========================================\n\n");

    /* Run mass testing */
    massTestHeapSort(pIEcoLab1, pIMem);
    
    /* Edge case testing */
    edgeCaseTests(pIEcoLab1, pIMem);
    
    /* Performance testing */
    performanceTest(pIEcoLab1, pIMem);

    printf("=========================================\n");
    printf("ALL TESTS COMPLETED\n");
    printf("=========================================\n");

    result = 0;

Release:

    /* Release interface bus */
    if (pIBus != 0) {
        pIBus->pVTbl->Release(pIBus);
    }

    /* Release memory allocator */
    if (pIMem != 0) {
        pIMem->pVTbl->Release(pIMem);
    }

    /* Release test interface */
    if (pIEcoLab1 != 0) {
        pIEcoLab1->pVTbl->Release(pIEcoLab1);
    }

    /* Release system interface */
    if (pISys != 0) {
        pISys->pVTbl->Release(pISys);
    }

    return result;
}
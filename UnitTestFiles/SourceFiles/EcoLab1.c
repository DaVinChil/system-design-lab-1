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

/*
 *
 * <сводка>
 *   Функция тестирования сортировки
 * </сводка>
 *
 * <описание>
 *   Функция для тестирования сортировки кучей
 * </описание>
 *
 */
void testHeapSort(IEcoLab1* pIEcoLab1, IEcoMemoryAllocator1* pIMem) {
    int16_t result = -1;
    int i;
    int sorted;
    
    /* Тест 1: Сортировка обычного массива */
    printf("=== Тест 1: Сортировка обычного массива ===\n");
    {
        int arr1[] = {12, 11, 13, 5, 6, 7};
        int n1 = sizeof(arr1) / sizeof(arr1[0]);
        
        printf("Исходный массив: ");
        for (i = 0; i < n1; i++) {
            printf("%d ", arr1[i]);
        }
        printf("\n");
        
        pIEcoLab1->pVTbl->qsort(pIEcoLab1, arr1, n1);
        
        printf("Отсортированный массив: ");
        for (i = 0; i < n1; i++) {
            printf("%d ", arr1[i]);
        }
        printf("\n");
        
        /* Проверка корректности сортировки */
        sorted = 1;
        for (i = 0; i < n1 - 1; i++) {
            if (arr1[i] > arr1[i + 1]) {
                sorted = 0;
                break;
            }
        }
        printf("Результат: %s\n\n", sorted ? "УСПЕХ" : "ОШИБКА");
    }
    
    /* Тест 2: Сортировка уже отсортированного массива */
    printf("=== Тест 2: Сортировка уже отсортированного массива ===\n");
    {
        int arr2[] = {1, 2, 3, 4, 5};
        int n2 = sizeof(arr2) / sizeof(arr2[0]);
        
        printf("Исходный массив: ");
        for (i = 0; i < n2; i++) {
            printf("%d ", arr2[i]);
        }
        printf("\n");
        
        pIEcoLab1->pVTbl->qsort(pIEcoLab1, arr2, n2);
        
        printf("Отсортированный массив: ");
        for (i = 0; i < n2; i++) {
            printf("%d ", arr2[i]);
        }
        printf("\n");
        
        sorted = 1;
        for (i = 0; i < n2 - 1; i++) {
            if (arr2[i] > arr2[i + 1]) {
                sorted = 0;
                break;
            }
        }
        printf("Результат: %s\n\n", sorted ? "УСПЕХ" : "ОШИБКА");
    }
    
    /* Тест 3: Сортировка массива в обратном порядке */
    printf("=== Тест 3: Сортировка массива в обратном порядке ===\n");
    {
        int arr3[] = {5, 4, 3, 2, 1};
        int n3 = sizeof(arr3) / sizeof(arr3[0]);
        
        printf("Исходный массив: ");
        for (i = 0; i < n3; i++) {
            printf("%d ", arr3[i]);
        }
        printf("\n");
        
        pIEcoLab1->pVTbl->qsort(pIEcoLab1, arr3, n3);
        
        printf("Отсортированный массив: ");
        for (i = 0; i < n3; i++) {
            printf("%d ", arr3[i]);
        }
        printf("\n");
        
        sorted = 1;
        for (i = 0; i < n3 - 1; i++) {
            if (arr3[i] > arr3[i + 1]) {
                sorted = 0;
                break;
            }
        }
        printf("Результат: %s\n\n", sorted ? "УСПЕХ" : "ОШИБКА");
    }
    
    /* Тест 4: Сортировка массива с одинаковыми элементами */
    printf("=== Тест 4: Сортировка массива с одинаковыми элементами ===\n");
    {
        int arr4[] = {3, 3, 3, 1, 1, 2, 2};
        int n4 = sizeof(arr4) / sizeof(arr4[0]);
        
        printf("Исходный массив: ");
        for (i = 0; i < n4; i++) {
            printf("%d ", arr4[i]);
        }
        printf("\n");
        
        pIEcoLab1->pVTbl->qsort(pIEcoLab1, arr4, n4);
        
        printf("Отсортированный массив: ");
        for (i = 0; i < n4; i++) {
            printf("%d ", arr4[i]);
        }
        printf("\n");
        
        sorted = 1;
        for (i = 0; i < n4 - 1; i++) {
            if (arr4[i] > arr4[i + 1]) {
                sorted = 0;
                break;
            }
        }
        printf("Результат: %s\n\n", sorted ? "УСПЕХ" : "ОШИБКА");
    }
    
    /* Тест 5: Сортировка массива с одним элементом */
    printf("=== Тест 5: Сортировка массива с одним элементом ===\n");
    {
        int arr5[] = {42};
        int n5 = sizeof(arr5) / sizeof(arr5[0]);
        
        printf("Исходный массив: ");
        for (i = 0; i < n5; i++) {
            printf("%d ", arr5[i]);
        }
        printf("\n");
        
        pIEcoLab1->pVTbl->qsort(pIEcoLab1, arr5, n5);
        
        printf("Отсортированный массив: ");
        for (i = 0; i < n5; i++) {
            printf("%d ", arr5[i]);
        }
        printf("\n");
        
        printf("Результат: %s\n\n", (n5 == 1 && arr5[0] == 42) ? "УСПЕХ" : "ОШИБКА");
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
    /* Указатель на системный интерфейс */
    IEcoSystem1* pISys = 0;
    /* Указатель на интерфейс работы с системной интерфейсной шиной */
    IEcoInterfaceBus1* pIBus = 0;
    /* Указатель на интерфейс работы с памятью */
    IEcoMemoryAllocator1* pIMem = 0;
    char_t* name = 0;
    char_t* copyName = 0;
    /* Указатель на тестируемый интерфейс */
    IEcoLab1* pIEcoLab1 = 0;

    /* Проверка и создание системного интрефейса */
    if (pISys == 0) {
        result = pIUnk->pVTbl->QueryInterface(pIUnk, &GID_IEcoSystem, (void **)&pISys);
        if (result != 0 && pISys == 0) {
        /* Освобождение системного интерфейса в случае ошибки */
            goto Release;
        }
    }

    /* Получение интерфейса для работы с интерфейсной шиной */
    result = pISys->pVTbl->QueryInterface(pISys, &IID_IEcoInterfaceBus1, (void **)&pIBus);
    if (result != 0 || pIBus == 0) {
        /* Освобождение в случае ошибки */
        goto Release;
    }
#ifdef ECO_LIB
    /* Регистрация статического компонента для работы со списком */
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoLab1, (IEcoUnknown*)GetIEcoComponentFactoryPtr_1F5DF16EE1BF43B999A434ED38FE8F3A);
    if (result != 0 ) {
        /* Освобождение в случае ошибки */
        goto Release;
    }
#endif
    /* Получение интерфейса управления памятью */
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoMemoryManager1, 0, &IID_IEcoMemoryAllocator1, (void**) &pIMem);

    /* Проверка */
    if (result != 0 || pIMem == 0) {
        /* Освобождение системного интерфейса в случае ошибки */
        goto Release;
    }

    /* Выделение блока памяти */
    name = (char_t *)pIMem->pVTbl->Alloc(pIMem, 10);

    /* Заполнение блока памяти */
    pIMem->pVTbl->Fill(pIMem, name, 'a', 9);


    /* Получение тестируемого интерфейса */
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoLab1, 0, &IID_IEcoLab1, (void**) &pIEcoLab1);
    if (result != 0 || pIEcoLab1 == 0) {
        /* Освобождение интерфейсов в случае ошибки */
        goto Release;
    }

    printf("=========================================\n");
    printf("Тестирование функции сортировки кучей\n");
    printf("=========================================\n\n");

    /* Запуск тестов */
    testHeapSort(pIEcoLab1, pIMem);

    printf("=========================================\n");
    printf("Все тесты завершены\n");
    printf("=========================================\n");

    result = 0;

    /* Освлбождение блока памяти */
    pIMem->pVTbl->Free(pIMem, name);

Release:

    /* Освобождение интерфейса для работы с интерфейсной шиной */
    if (pIBus != 0) {
        pIBus->pVTbl->Release(pIBus);
    }

    /* Освобождение интерфейса работы с памятью */
    if (pIMem != 0) {
        pIMem->pVTbl->Release(pIMem);
    }

    /* Освобождение тестируемого интерфейса */
    if (pIEcoLab1 != 0) {
        pIEcoLab1->pVTbl->Release(pIEcoLab1);
    }


    /* Освобождение системного интерфейса */
    if (pISys != 0) {
        pISys->pVTbl->Release(pISys);
    }

    return result;
}
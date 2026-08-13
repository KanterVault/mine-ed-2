#include "threads.h"

//pthread_t* math_threads = NULL;
//int* args = NULL;
//bool thread_live = false;
//#define test_instance_count (int)600
//#define threads_count (int)16



// math_threads = (pthread_t*)malloc(sizeof(pthread_t) * threads_count);
// args = (int*)malloc(sizeof(int) * threads_count * 4);
// thread_live = true;
// int args_count = 0;
// for (int i = 0; i < threads_count; i++) {
//     int side = test_instance_count / threads_count;
//     *(args + args_count + 0) = 0;
//     *(args + args_count + 1) = test_instance_count;
//     *(args + args_count + 2) = side * i;
//     *(args + args_count + 3) = side * i + side;
//     pthread_create(math_threads + i, NULL, math_thread_func, (args + args_count));
//     args_count += 4;
// }

// float a = 0.0f;
// float b = 0.0f;
// float c = 0.0f;
// float d = 0.0f;
// void* math_thread_func(void* arg) {
//     int* sizes = (int*)arg;
//     wprintf(L"Sizes: %d, %d, %d, %d.\n", *(sizes + 0), *(sizes + 1), *(sizes + 2), *(sizes + 3));
//     wprintf(L"Math_thread_func started.\n");
//     while (thread_live)
//     {
//         struct timespec req = {0, ms_to_nanosec(16)};
//         int i = 0;
//         a += 0.08;
//         b += 0.04;
//         c += 0.02;
//         d += 0.02;
//         for (int z = *(sizes + 2); z < *(sizes + 3); z++) {
//             if (z % (test_instance_count / threads_count) == 0) nanosleep(&req, NULL);
//             if (thread_live == false) return NULL;
//             for (int x = *(sizes + 0); x < *(sizes + 1); x++) {
//                 i = z * test_instance_count + x;
//                 mat4* buf_addr = (((mat4*)(&ubuffer)) + i);
//                 float ns = noise_handler(((float)x + c) * 0.15f, ((float)z + d) * 0.15f) * 20.0f;
//                 glm_translate_make(*buf_addr, (vec3){(float)x, ns, (float)z});
//                 glm_rotate(*buf_addr, glm_rad(a + ns * 26.0) + (float)x, (vec3){0.0f, 1.0f, 0.0f});
//                 glm_rotate(*buf_addr, glm_rad(b + ns * 26.0) + (float)z, (vec3){1.0f, 0.0f, 0.0f});
//                 float sc = glm_clamp(ns * 0.1f + 1.0f, 0.5f, 1.5f);
//                 glm_scale(*buf_addr, (vec3){ sc, sc, sc });
//             }
//         }
//     }
//     return NULL;
// }
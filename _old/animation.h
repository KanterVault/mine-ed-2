/* animation.h */
#ifndef ANIMATION
#define ANIMATION
#include "gltf_loader.h"

typedef struct {
    int   anim_index;   /* индекс в Scene.animations */
    float time;         /* текущее время */
    bool  looping;
    bool  playing;
} AnimPlayer;

/* Инициализация плеера */
void  anim_player_init  (AnimPlayer *p, int anim_index, bool loop);

/* Обновление: применяет анимацию к узлам сцены, пересчитывает матрицы */
void  anim_player_update(AnimPlayer *p, Scene *scene, float delta_time);

/* Вычисляет массив joint-матриц для скина (для uniform в шейдер) */
void  anim_compute_joint_matrices(const Scene *scene,
                                  const Skin  *skin,
                                  mat4        *out_matrices,  /* [joint_count] */
                                  const mat4  *node_world_inv /* мировая инверсия узла-меша */);
#endif
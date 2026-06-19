/*
** EPITECH PROJECT, 2026
** wolf3d
** File description:
** particle system
*/

#include "my.h"

void init_particles(particles_sys_t *ps)
{
    for (int i = 0; i < PARTICLES; i++)
        ps->particles[i].actived = 0;
    ps->clock = sfClock_create();
}

void free_particles(particles_sys_t *ps)
{
    if (ps->clock)
        sfClock_destroy(ps->clock);
}

static void spawn_particle(particle_t *p, sfVector2f *pos)
{
    float angle = ((rand() % 120 - 60) * M_PI) / 180.0f;
    float speed = 5.0f + (rand() % 600) / 100.0f;

    p->x = pos->x;
    p->y = pos->y;
    p->vx = cosf(angle) * speed;
    p->vy = sinf(angle) * speed - 4.0f;
    p->lifetime = 0.25f + (rand() % 15) / 100.0f;
    if (p->lifetime <= 0.0f)
        p->lifetime = 0.25f;
    p->elapsed = 0.0f;
    p->actived = 1;
}

void spawn_particles(particles_sys_t *ps, sfVector2f *pos, gun_t *gun)
{
    if (gun->state != GUN_FIRING)
        return;
    for (int i = 0; i < PARTICLES; i++)
        if (!ps->particles[i].actived)
            spawn_particle(&ps->particles[i], pos);
}

static void update_particle(particle_t *p, float dt)
{
    p->elapsed += dt;
    if (p->elapsed >= p->lifetime){
        p->actived = 0;
        return;
    }
    p->x += p->vx;
    p->y += p->vy;
    p->vy += 0.1f;
}

static float get_dt(particles_sys_t *ps)
{
    float dt = 0.0f;

    if (!ps->clock)
        return dt;
    dt = sfTime_asSeconds(sfClock_getElapsedTime(ps->clock));
    sfClock_restart(ps->clock);
    return dt;
}

void update_particles(particles_sys_t *ps)
{
    float dt = get_dt(ps);

    for (int i = 0; i < PARTICLES; i++)
        if (ps->particles[i].actived)
            update_particle(&ps->particles[i], dt);
}

static sfColor get_particle_color(particle_t *p)
{
    float ratio = 0.0f;

    if (p->lifetime <= 0.0f)
        return sfColor_fromRGBA(0, 0, 0, 0);
    ratio = 1.0f - (p->elapsed / p->lifetime);
    if (ratio < 0.0f)
        ratio = 0.0f;
    return sfColor_fromRGBA(255, 255, 255, (sfUint8)(200 * ratio));
}

void draw_particles(sfRenderWindow *window, particles_sys_t *ps)
{
    sfRectangleShape *rect = sfRectangleShape_create();

    if (!rect)
        return;
    sfRectangleShape_setSize(rect, (sfVector2f){12.0f, 12.0f});
    for (int i = 0; i < PARTICLES; i++){
        if (!ps->particles[i].actived)
            continue;
        sfRectangleShape_setFillColor(rect,
            get_particle_color(&ps->particles[i]));
        sfRectangleShape_setPosition(rect,
            (sfVector2f){ps->particles[i].x, ps->particles[i].y});
        sfRenderWindow_drawRectangleShape(window, rect, NULL);
    }
    sfRectangleShape_destroy(rect);
}

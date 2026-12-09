#include "rendering.h"
#include <string.h>
#include "cube.h"
#include "matrix.h"
#include "util.h"
#include <limits.h>

GLuint gen_plant_buffer(float x, float y, float z, float n, int w) {
    GLfloat *data = malloc_faces(10, 4);
    float ao = 0;
    float light = 1;
    make_plant(data, ao, light, x, y, z, n, w, 45);
    return gen_faces(10, 4, data);
}

GLuint gen_player_buffer(float x, float y, float z, float rx, float ry) {
    GLfloat *data = malloc_faces(10, 6);
    make_player(data, x, y, z, rx, ry);
    return gen_faces(10, 6, data);
}

GLuint gen_text_buffer(float x, float y, float n, char *text) {
    size_t length = strlen(text);
    GLfloat *data = malloc_faces(4, length);
    for (size_t i = 0; i < length; i++) {
        make_character(data + i * 24, x, y, n / 2, n, text[i]);
        x += n;
    }
    return gen_faces(4, length, data);
}

static void enable_attrib(GLint location) {
    if (location >= 0) {
        glEnableVertexAttribArray((GLuint)location);
    }
}

static void disable_attrib(GLint location) {
    if (location >= 0) {
        glDisableVertexAttribArray((GLuint)location);
    }
}

static void set_attrib_pointer(
    GLint location,
    GLint components,
    GLsizei stride,
    size_t offset
) {
    if (location >= 0) {
        glVertexAttribPointer(
            (GLuint)location,
            components,
            GL_FLOAT,
            GL_FALSE,
            stride,
            (const GLvoid *)offset
        );
    }
}

void draw_triangles_3d_ao(Attrib *attrib, GLuint buffer, size_t count) {
    glBindBuffer(GL_ARRAY_BUFFER, buffer);

    enable_attrib(attrib->position);
    enable_attrib(attrib->normal);
    enable_attrib(attrib->uv);

    set_attrib_pointer(attrib->position, 3, sizeof(GLfloat) * 10, 0);
    set_attrib_pointer(attrib->normal, 3, sizeof(GLfloat) * 10, sizeof(GLfloat) * 3);
    set_attrib_pointer(attrib->uv, 4, sizeof(GLfloat) * 10, sizeof(GLfloat) * 6);

    if (count > INT_MAX) {
        return;
    }
    glDrawArrays(GL_TRIANGLES, 0, (GLsizei)count);

    disable_attrib(attrib->position);
    disable_attrib(attrib->normal);
    disable_attrib(attrib->uv);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void draw_triangles_3d_text(Attrib *attrib, GLuint buffer, size_t count) {
    glBindBuffer(GL_ARRAY_BUFFER, buffer);

    enable_attrib(attrib->position);
    enable_attrib(attrib->uv);

    set_attrib_pointer(attrib->position, 3, sizeof(GLfloat) * 5, 0);
    set_attrib_pointer(attrib->uv, 2, sizeof(GLfloat) * 5, sizeof(GLfloat) * 3);

    if (count > INT_MAX) {
        return;
    }
    glDrawArrays(GL_TRIANGLES, 0, (GLsizei)count);

    disable_attrib(attrib->position);
    disable_attrib(attrib->uv);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void draw_triangles_3d(Attrib *attrib, GLuint buffer, int count) {
    glBindBuffer(GL_ARRAY_BUFFER, buffer);

    enable_attrib(attrib->position);
    enable_attrib(attrib->normal);
    enable_attrib(attrib->uv);

    set_attrib_pointer(attrib->position, 3, sizeof(GLfloat) * 8, 0);
    set_attrib_pointer(attrib->normal, 3, sizeof(GLfloat) * 8, sizeof(GLfloat) * 3);
    set_attrib_pointer(attrib->uv, 2, sizeof(GLfloat) * 8, sizeof(GLfloat) * 6);

    glDrawArrays(GL_TRIANGLES, 0, count);

    disable_attrib(attrib->position);
    disable_attrib(attrib->normal);
    disable_attrib(attrib->uv);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void draw_triangles_2d(Attrib *attrib, GLuint buffer, int count) {
    glBindBuffer(GL_ARRAY_BUFFER, buffer);

    enable_attrib(attrib->position);
    enable_attrib(attrib->uv);

    set_attrib_pointer(attrib->position, 2, sizeof(GLfloat) * 4, 0);
    set_attrib_pointer(attrib->uv, 2, sizeof(GLfloat) * 4, sizeof(GLfloat) * 2);

    glDrawArrays(GL_TRIANGLES, 0, count);

    disable_attrib(attrib->position);
    disable_attrib(attrib->uv);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void draw_lines(Attrib *attrib, GLuint buffer, int components, int count) {
    glBindBuffer(GL_ARRAY_BUFFER, buffer);

    enable_attrib(attrib->position);
    set_attrib_pointer(attrib->position, components, 0, 0);

    glDrawArrays(GL_LINES, 0, count);

    disable_attrib(attrib->position);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void draw_chunk(Attrib *attrib, Chunk *chunk) {
    draw_triangles_3d_ao(attrib, chunk->buffer, chunk->faces * 6);
}

void draw_item(Attrib *attrib, GLuint buffer, size_t count) {
    draw_triangles_3d_ao(attrib, buffer, count);
}

void draw_text(Attrib *attrib, GLuint buffer, int length) {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    draw_triangles_2d(attrib, buffer, length * 6);
    glDisable(GL_BLEND);
}

void draw_signs(Attrib *attrib, Chunk *chunk) {
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(-8, -1024);
    draw_triangles_3d_text(attrib, chunk->sign_buffer, chunk->sign_faces * 6);
    glDisable(GL_POLYGON_OFFSET_FILL);
}

void draw_sign(Attrib *attrib, GLuint buffer, size_t length) {
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(-8, -1024);
    draw_triangles_3d_text(attrib, buffer, length * 6);
    glDisable(GL_POLYGON_OFFSET_FILL);
}

void draw_cube(Attrib *attrib, GLuint buffer) {
    draw_item(attrib, buffer, 36);
}

void draw_plant(Attrib *attrib, GLuint buffer) {
    draw_item(attrib, buffer, 24);
}

void draw_player(Attrib *attrib, Player *player) {
    draw_cube(attrib, player->buffer);
}

static GLuint gen_crosshair_buffer(int width, int height, int scale) {
    int x = width / 2;
    int y = height / 2;
    int p = 10 * scale;
    float data[] = {
        x, y - p, x, y + p,
        x - p, y, x + p, y
    };
    return gen_buffer(sizeof(data), data);
}

void render_text(
    Attrib *attrib, int justify, float x, float y, float n, char *text,
    int win_width, int win_height)
{
    float matrix[16];
    set_matrix_2d(matrix, win_width, win_height);
    glUseProgram(attrib->program);
    glUniformMatrix4fv(attrib->matrix, 1, GL_FALSE, matrix);
    glUniform1i(attrib->sampler, 1);
    glUniform1i(attrib->extra1, 0);
    size_t length = strlen(text);
    x -= n * justify * (length - 1) / 2;
    GLuint buffer = gen_text_buffer(x, y, n, text);
    draw_text(attrib, buffer, (int)length);
    del_buffer(buffer);
}

void render_crosshairs(Attrib *attrib, int width, int height, int scale) {
    float matrix[16];
    set_matrix_2d(matrix, width, height);
    glUseProgram(attrib->program);
    glLineWidth(4 * scale);
    glEnable(GL_COLOR_LOGIC_OP);
    glUniformMatrix4fv(attrib->matrix, 1, GL_FALSE, matrix);
    GLuint crosshair_buffer = gen_crosshair_buffer(width, height, scale);
    draw_lines(attrib, crosshair_buffer, 2, 4);
    del_buffer(crosshair_buffer);
    glDisable(GL_COLOR_LOGIC_OP);
}

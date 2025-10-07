/**********************************************\
*
*  OpenGL ES 2.0 example code.
*  by Andrey A. Ugolnik
*  https://github.com/reybits
*
\**********************************************/

#include <cstdio>
#include <GLES2/gl2.h>

int loadShader(GLenum type, const char* shader)
{
    int ret = glCreateShader(type);
    if (ret == 0)
    {
        return ret;
    }

    glShaderSource(ret, 1, (const GLchar**)&shader, 0);
    glCompileShader(ret);

    int success = 0;
    glGetShaderiv(ret, GL_COMPILE_STATUS, &success);
    if (success == 0)
    {
        // char errorMsg[2048];
        // glGetShaderInfoLog(ret, sizeof(errorMsg), 0, errorMsg);
        // printf("Shader error: %s\n", errorMsg);
        printf("Shader error\n");
        glDeleteShader(ret);

        ret = 0;
    }

    return ret;
}

int loadShaderProgram(const char* vertSource, const char* pixelSource)
{
    // load in the two individual shaders
    int vertShader = loadShader(GL_VERTEX_SHADER, vertSource);
    int pixelShader = loadShader(GL_FRAGMENT_SHADER, pixelSource);

    // create a "program" which is a vertex/pixel shader pair.
    int ret = glCreateProgram();
    if (ret == 0)
    {
        return ret;
    }

    glAttachShader(ret, vertShader);
    glAttachShader(ret, pixelShader);

    // assign vertex attributes to positions inside
    // glVertexAttribPointer calls
    glBindAttribLocation(ret, AP_POS, "position");
    glBindAttribLocation(ret, AP_NORMAL, "normal");
    glBindAttribLocation(ret, AP_DIFFUSE, "diffuse");
    glBindAttribLocation(ret, AP_SPECULAR, "specular");
    glBindAttribLocation(ret, AP_UV1, "uv1");
    glLinkProgram(ret);

    int linked = 0;
    glGetProgramiv(ret, GL_LINK_STATUS, &linked);
    if (linked == 0)
    {
        glDeleteProgram(ret);
        printf("Failed to link shader program.\n");

        return 0;
    }

    return ret;
}

void drawSomething(void)
{
    // tell opengl which shaders to use for rendering
    glUseProgram(mShaderProgram);

    // set any values on the shader that you want to use.

    // set up the vertex buffer using glVertexAttribPointer

    // calls and the same positions used during the linking.

    // then draw like usual.
    glDrawElements(GL_TRIANGLES, numTris, GL_UNSIGNED_SHORT, 0);
}

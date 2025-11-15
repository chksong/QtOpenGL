// Copyright (C) 2016 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR BSD-3-Clause

#include "openglwindow.h"

#include <QGuiApplication>
#include <QMatrix4x4>
#include <QOpenGLShaderProgram>
#include <QOpenGLBuffer>
#include <QScreen>
#include <QtMath>
#include <QDateTime>
#include <QOpenGLVertexArrayObject>


//! [1]
class TriangleWindow : public OpenGLWindow
{
public:
    using OpenGLWindow::OpenGLWindow;

    void initialize() override;
    void render() override;

private:
    GLint m_matrixUniform = 0;
    QOpenGLShaderProgram shaderProgram0;
    QOpenGLShaderProgram shaderProgram1;

   // QOpenGLBuffer vboddddd (QOpenGLBuffer::VertexBuffer);
    QOpenGLBuffer vbos[2] = {
        QOpenGLBuffer(QOpenGLBuffer::VertexBuffer),
        QOpenGLBuffer(QOpenGLBuffer::VertexBuffer)
    };
    QOpenGLVertexArrayObject vaos[2];

  //  QOpenGLShaderProgram *m_program = deleter;
    int m_frame = 0;

    int colorLocation  = 0  ;
};
//! [1]

//! [2]
int main(int argc, char **argv)
{
    QGuiApplication app(argc, argv);

    QSurfaceFormat format;
    format.setSamples(16);

    TriangleWindow window;
    window.setFormat(format);
    window.resize(640, 480);
    window.show();

    window.setAnimating(true);

    return app.exec();
}
//! [2]

//! [3]
static const char *vertexShaderSource = "attribute highp vec4 posAttr;\n"
                                        "attribute lowp vec4 colAttr;\n"
                                        "varying lowp vec4 col;\n"
                                        "uniform highp mat4 matrix;\n"
                                        "void main() {\n"
                                        "   col = colAttr;\n"
                                        "   gl_Position = matrix * posAttr;\n"
                                        "}\n";

static const char *fragmentShaderSource = "varying lowp vec4 col;\n"
                                          "void main() {\n"
                                          "   gl_FragColor = col;\n"
                                          "}\n";
//! [3]

//! [4]
void TriangleWindow::initialize()
{
    initializeOpenGLFunctions();

    // 顶点数据
    // GLfloat vertices[] = {
    //     0.0f,  0.5f,
    //     -0.5f, -0.5f,
    //     0.5f, -0.5f
    // };

    GLfloat firstTriangle[] = {
        // positions         // colors
        0.5f, -0.5f, 0.5f,  1.0f, 0.0f, 0.0f,  // bottom right
        -0.5f, -0.5f, 0.5f,  0.0f, 1.0f, 0.0f,  // bottom left
        0.0f,  0.5f, 0.5f,  0.0f, 0.0f, 1.0f   // top
    };
    GLfloat secondTriangle[] = {
        0.0f, -0.5f, 0.0f,  // left
        0.9f, -0.5f, 0.0f,  // right
        0.45f, 0.5f, 0.0f   // top
    };

    // 创建并绑定 VAO
    vaos[0].create();
    vaos[0].bind();

    // 创建并绑定 VBO
    vbos[0].create();
    vbos[0].bind();
    vbos[0].allocate(firstTriangle, sizeof(firstTriangle));

    QOpenGLFunctions *f = QOpenGLContext::currentContext()->functions();
    f->glEnableVertexAttribArray(0);
    f->glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);

    f->glEnableVertexAttribArray(1);
    f->glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));

    // 解绑 VAO 和 VBO
    vaos[0].release();
    vbos[0].release();


    // 创建并绑定 VAO
    vaos[1].create();
    vaos[1].bind();

    // 创建并绑定 VBO
    vbos[1].create();
    vbos[1].bind();
    vbos[1].allocate(secondTriangle, sizeof(secondTriangle));
    // QOpenGLFunctions *f = QOpenGLContext::currentContext()->functions();
    f->glEnableVertexAttribArray(0);
    // f->glEnableVertexAttribArray(1);
    f->glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat),  nullptr);
    // 解绑 VAO 和 VBO
    vaos[1].release();
    vbos[1].release();

    // 编译着色器
    shaderProgram0.addShaderFromSourceCode(QOpenGLShader::Vertex,
                                          "#version 330 core\n"
                                          "layout (location = 0) in vec3 aPos;\n"
                                         "layout (location = 1) in vec3 aColor;\n"
                                           "out vec3 ourColor;\n"
                                          "void main()\n"
                                          "{\n"
                                          "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
                                          "   ourColor = aColor;\n"
                                          "}\0");
    shaderProgram0.addShaderFromSourceCode(QOpenGLShader::Fragment,
                                          "#version 330 core\n"
                                          "out vec4 FragColor;\n"
                                           "in vec3 ourColor;\n"
                                          "void main()\n"
                                          "{\n"
                                          "   FragColor = vec4(ourColor, 1.0f);\n"
                                          "}\n\0");
    shaderProgram0.link();
    shaderProgram0.bind();



    shaderProgram0.release();


    // 编译着色器
    shaderProgram1.addShaderFromSourceCode(QOpenGLShader::Vertex,
                                          "#version 330 core\n"
                                          "layout (location = 0) in vec3 aPos;\n"
                                          "void main()\n"
                                          "{\n"
                                          "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
                                          "}\0");
    shaderProgram1.addShaderFromSourceCode(QOpenGLShader::Fragment,
                                          "#version 330 core\n"
                                          "out vec4 FragColor;\n"
                                          "uniform vec4 ourColor;\n"
                                          "void main()\n"
                                          "{\n"
                                          "   FragColor = ourColor;\n"
                                          "}\n\0");
    shaderProgram1.link();
    shaderProgram1.bind();
    colorLocation = shaderProgram1.uniformLocation("ourColor");
    Q_ASSERT(colorLocation != -1);
    shaderProgram1.release();

}
//! [4]

//! [5]
void TriangleWindow::render()
{
    const qreal retinaScale = devicePixelRatio();
    glViewport(0, 0, width() * retinaScale, height() * retinaScale);

    glClear(GL_COLOR_BUFFER_BIT);

    float greenValue = static_cast<float>(sin(QDateTime::currentSecsSinceEpoch()) / 2.0 + 0.5);

    shaderProgram0.bind();
    vaos[0].bind();
    glDrawArrays(GL_TRIANGLES, 0, 3);
    vaos[0].release();

    shaderProgram1.bind();
    vaos[1].bind();
    shaderProgram0.setUniformValue(colorLocation,QVector4D(0.0f, greenValue, 0.0f, 1.0f));
    glDrawArrays(GL_TRIANGLES, 0, 3);
    vaos[1].release();

    shaderProgram0.release();
    shaderProgram1.release();
}
//! [5]

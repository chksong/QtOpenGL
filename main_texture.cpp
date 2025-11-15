// Copyright (C) 2016 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR BSD-3-Clause

#include "openglwindow.h"

#include <QGuiApplication>
#include <QMatrix4x4>
#include <QOpenGLShaderProgram>
#include <QOpenGLBuffer>
#include <QOpenGLTexture>
#include <QScreen>
#include <QtMath>
#include <QDateTime>
#include <QOpenGLVertexArrayObject>


//! [1]
class TriangleWindow : public OpenGLWindow
{
public:
    using OpenGLWindow::OpenGLWindow;

    ~TriangleWindow() ;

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

    QOpenGLBuffer indexBuf{QOpenGLBuffer::IndexBuffer};
    QOpenGLTexture *ptextures {nullptr} ;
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
// static const char *vertexShaderSource = "attribute highp vec4 posAttr;\n"
//                                         "attribute lowp vec4 colAttr;\n"
//                                         "varying lowp vec4 col;\n"
//                                         "uniform highp mat4 matrix;\n"
//                                         "void main() {\n"
//                                         "   col = colAttr;\n"
//                                         "   gl_Position = matrix * posAttr;\n"
//                                         "}\n";

// static const char *fragmentShaderSource = "varying lowp vec4 col;\n"
//                                           "void main() {\n"
//                                           "   gl_FragColor = col;\n"
//                                           "}\n";
//! [3

TriangleWindow::~TriangleWindow()
{
    delete ptextures  ;
}

//! [4]
void TriangleWindow::initialize()
{
    initializeOpenGLFunctions();


    GLfloat vertices[] = {
        // positions          // colors           // texture coords
        0.5f,  0.5f, 0.0f,   1.0f, 0.0f, 0.0f,   1.0f, 1.0f, // top right
        0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f, // bottom right
        -0.5f, -0.5f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f, // bottom left
        -0.5f,  0.5f, 0.0f,   1.0f, 1.0f, 0.0f,   0.0f, 1.0f  // top left
    };
    unsigned int indices[] = {
        0, 1, 3, // first triangle
        1, 2, 3  // second triangle
    };

    // 创建并绑定 VAO
    vaos[0].create();
    vaos[0].bind();

    // 创建并绑定 VBO
    vbos[0].create();
    vbos[0].bind();
    vbos[0].allocate(vertices, sizeof(vertices));

    indexBuf.create() ;
    indexBuf.bind();
    indexBuf.allocate(indices, sizeof(indices));


    QOpenGLFunctions *f = QOpenGLContext::currentContext()->functions();
    f->glEnableVertexAttribArray(0);
    f->glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);

    f->glEnableVertexAttribArray(1);
    f->glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));

    f->glEnableVertexAttribArray(2);
    f->glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));



    // 解绑 VAO 和 VBO
    vaos[0].release();
    vbos[0].release();

    // 加载图像数据
    QImage img(":/resources/textures/container.jpg");



    ptextures = new QOpenGLTexture(QImage(QString(":/resources/textures/container.jpg")) );
    ptextures->setData(img) ;
    // 设置过滤和环绕模式
    ptextures->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
    ptextures->setMagnificationFilter(QOpenGLTexture::Linear);
    // ptextures->setWrapMode(QOpenGLTexture::Repeat);


    // 编译着色器
    shaderProgram0.addShaderFromSourceCode(QOpenGLShader::Vertex,
                                           "#version 330 core\n"
                                           "layout (location = 0) in vec3 aPos;\n"
                                           "layout (location = 1) in vec3 aColor;\n"
                                           "layout (location = 2) in vec2 aTexCoord;\n"
                                           "out vec3 ourColor;\n"
                                           "out vec2 TexCoord;\n"
                                           "void main()\n"
                                           "{\n"
                                           "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
                                           "   ourColor = aColor;\n"
                                           "TexCoord = vec2(aTexCoord.x, aTexCoord.y);\n"
                                           "}\0");
    shaderProgram0.addShaderFromSourceCode(QOpenGLShader::Fragment,
                                           "#version 330 core\n"
                                           "out vec4 FragColor;\n"
                                           "in vec3 ourColor;\n"
                                           "in vec2 TexCoord;\n"
                                           "uniform sampler2D texture1;\n"
                                           "void main()\n"
                                           "{\n"
                                           "   FragColor = texture(texture1, TexCoord);\n"
                                           "}\n\0");
    shaderProgram0.link();
    shaderProgram0.bind();



    shaderProgram0.release();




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

    ptextures->bind() ;

    vaos[0].bind();
    //  glDrawArrays(GL_TRIANGLES, 0, 3);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    vaos[0].release();

    shaderProgram0.release();

    // shaderProgram1.bind();
    // vaos[1].bind();
    // shaderProgram0.setUniformValue(colorLocation,QVector4D(0.0f, greenValue, 0.0f, 1.0f));
    // glDrawArrays(GL_TRIANGLES, 0, 3);
    // vaos[1].release();

    // shaderProgram1.release();
}
//! [5]

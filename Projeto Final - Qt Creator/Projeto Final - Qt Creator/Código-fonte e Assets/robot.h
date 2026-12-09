// Copyright (C) 2016 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR BSD-3-Clause

#ifndef ROBOT_H
#define ROBOT_H

#include <QGraphicsItem>

QT_BEGIN_NAMESPACE
class QGraphicsSceneMouseEvent;
class QParallelAnimationGroup;
QT_END_NAMESPACE

// HERANÇA (Nível 1): Classe base para todas as partes do robô, herdando de QGraphicsObject
class RobotPart : public QGraphicsObject
{
public:
    RobotPart(QGraphicsItem *parent = nullptr);

protected:
    // POLIMORFISMO: Eventos de arrastar e soltar compartilhados e sobrescritos pelas subclasses
    void dragEnterEvent(QGraphicsSceneDragDropEvent *event) override;
    void dragLeaveEvent(QGraphicsSceneDragDropEvent *event) override;
    void dropEvent(QGraphicsSceneDragDropEvent *event) override;

    // ENCAPSULAMENTO (protected): Atributos acessíveis apenas à própria classe e suas subclasses
    QColor color = Qt::lightGray;
    bool dragOver = false;
};

// HERANÇA (Nível 2): Especialização para a cabeça do robô (aceita cores e imagens)
class RobotHead : public RobotPart
{
public:
    RobotHead(QGraphicsItem *parent = nullptr);

    // POLIMORFISMO: Geometria e renderização específicas da cabeça
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget = nullptr) override;

protected:
    // POLIMORFISMO: Sobrescreve os eventos de RobotPart para aceitar também imagens
    void dragEnterEvent(QGraphicsSceneDragDropEvent *event) override;
    void dropEvent(QGraphicsSceneDragDropEvent *event) override;

private:
    // ENCAPSULAMENTO: Imagem opcional da cabeça protegida como privada
    QPixmap pixmap;
};

// HERANÇA (Nível 2): Especialização para o tronco do robô
class RobotTorso : public RobotPart
{
public:
    using RobotPart::RobotPart;

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget = nullptr) override;
};

// HERANÇA (Nível 2): Especialização para os membros (braços e pernas) do robô
class RobotLimb : public RobotPart
{
public:
    RobotLimb(QGraphicsItem *parent = nullptr);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget = nullptr) override;
};

// HERANÇA (Nível 2) e COMPOSIÇÃO: Classe principal que agrupa e anima todas as partes do robô
class Robot : public RobotPart
{
public:
    Robot(QGraphicsItem *parent = nullptr);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget = nullptr) override;
};

#endif
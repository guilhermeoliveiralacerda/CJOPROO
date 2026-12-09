// Copyright (C) 2016 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR BSD-3-Clause

#ifndef COLORITEM_H
#define COLORITEM_H

#include <QGraphicsItem>

// HERANÇA: A classe ColorItem herda de QGraphicsItem para ser exibida na cena gráfica
class ColorItem : public QGraphicsItem
{
public:
    ColorItem();

    // POLIMORFISMO: Sobrescrita de métodos virtuais para definir área delimitadora e renderização
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

protected:
    // POLIMORFISMO: Sobrescrita de eventos de mouse para controlar o arrastar e soltar (drag and drop)
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent *event) override;

private:
    // ENCAPSULAMENTO: A cor do item é mantida privada, acessível apenas internamente pela classe
    QColor color;
};

#endif
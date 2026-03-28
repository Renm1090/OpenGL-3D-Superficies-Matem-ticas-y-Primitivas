# 🚀 OpenGL 3D: Superficies y Primitivas

**Modelado Matemático - BUAP 2026**

---

## 📌 Descripción del Proyecto

Este proyecto implementa una escena tridimensional utilizando **OpenGL 3.3**.  
Se enfoca en demostrar la generación de geometría compleja mediante ecuaciones paramétricas y su convivencia con primitivas gráficas estándar dentro de una misma escena.

---

## 📸 Resultados Visuales

A continuación se presenta una captura de pantalla de la escena 3D en ejecución.  
Se puede apreciar la composición de las tres figuras rotando en tiempo real.

<p align="center">
  <img src="https://drive.google.com/uc?export=view&id=1alVKPc6u8D8Nn826rE1hPPBNvSCHKwyz" width="600">
</p>



---

## 📐 Fundamento Matemático

Para la generación de las superficies curvas, se evaluaron funciones trigonométricas dentro de ciclos iterativos, permitiendo un control total sobre la teselación de la malla.

**Ecuación Paramétrica de la Esfera:**

```
x = r * sin(φ) * cos(θ)
y = r * sin(φ) * sin(θ)
z = r * cos(φ)
```

---

## 🛠️ Tecnologías Utilizadas

- **C++**: Lógica principal y manejo de memoria  
- **GLFW & GLAD**: Creación de ventana y manejo del contexto de OpenGL  
- **Coordenadas homogéneas (4x4)**: Transformaciones afines (traslación, rotación, escala)

---

## 👨‍💻 Autor

**Renm**  
Ingeniería en Ciencias de la Computación (ICC)  
Benemérita Universidad Autónoma de Puebla (BUAP)

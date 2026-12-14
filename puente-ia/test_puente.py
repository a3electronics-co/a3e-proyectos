# Correr: A3_TOKEN=x python -m pytest test_puente.py   (o: A3_TOKEN=x python test_puente.py)
import os

os.environ.setdefault("A3_TOKEN", "x")
import puente


def test_pantalla_sin_tildes_ni_comillas():
    assert puente.para_pantalla('Ventila "ya", fuga de gas en cocina!') == "Ventila ya, fuga de gas en cocina!"
    assert puente.para_pantalla("Riego: acción") == "Riego: accion"
    assert len(puente.para_pantalla("x" * 99)) == 40


def test_avisos_con_espera():
    puente.ultimo_aviso.clear()
    assert not puente.debe_avisar("p", "normal", False, 1000)
    assert puente.debe_avisar("p", "atencion", False, 1000)
    puente.ultimo_aviso["p"] = 1000
    assert not puente.debe_avisar("p", "peligro", True, 1000 + puente.ESPERA_AVISOS - 1)
    assert puente.debe_avisar("p", "peligro", True, 1000 + puente.ESPERA_AVISOS)


if __name__ == "__main__":
    test_pantalla_sin_tildes_ni_comillas(); test_avisos_con_espera(); print("ok")

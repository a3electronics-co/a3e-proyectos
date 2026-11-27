// Robot seguidor de línea con micro:bit V2.2 y ELECFREAKS Smart Cutebot.
// A3 Electronics: https://a3electronics-54165.web.app/proyectos/robot-cutebot-microbit
// En https://makecode.microbit.org crea un proyecto, agrega la extensión "cutebot"
// (Extensiones > buscar "cutebot"), pasa a la vista JavaScript y pega este código.

const VELOCIDAD = 30
const OBSTACULO_CM = 10

basic.showIcon(IconNames.Happy)

basic.forever(function () {
    if (cuteBot.ultrasonic(cuteBot.SonarUnit.Centimeters) < OBSTACULO_CM) {
        cuteBot.stopcar()
        basic.showIcon(IconNames.No)
        return
    }
    basic.showArrow(ArrowNames.North)
    if (cuteBot.tracking(cuteBot.TrackingState.L_R_line)) {
        cuteBot.motors(VELOCIDAD, VELOCIDAD)          // los dos sensores sobre la línea: recto
    } else if (cuteBot.tracking(cuteBot.TrackingState.L_line_R_unline)) {
        cuteBot.motors(0, VELOCIDAD)                  // la línea quedó a la izquierda
    } else if (cuteBot.tracking(cuteBot.TrackingState.L_unline_R_line)) {
        cuteBot.motors(VELOCIDAD, 0)                  // la línea quedó a la derecha
    } else {
        cuteBot.motors(-VELOCIDAD / 2, VELOCIDAD / 2) // perdió la línea: busca girando
    }
})

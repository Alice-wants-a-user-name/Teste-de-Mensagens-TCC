//importa as bibliotecas necessárias//
import QtQuick 2.8
import QtQuick.Window 2.2
import QtQuick.Controls 2.3
import QtQuick.Controls.Imagine 2.3
import QtQuick.Layouts
import udpSocketSend 1.0

//cria uma janela onde vão ser disposto os componentes//
Window {
     id: appWindow
     visible: true
     width: 250
     height: 220
     color: "#000000"
     //title: qsTr("SIMTerface")
    // através das propriedades conseguimos transferir os dados do programa c++ para o qml onde são declarados//
     property double speed: 0.0
     property double rpm: 0.0
     property string gear: "N"
     property double lateral_acceleration: 0.0
     property double longitudinal_acceleration: 0.0
     property double throttle_pedal: 0.0
     property double brake_pedal: 0.0
     property double sine: 0.0
     property double cosine: 0.0
     property double minSpeed: 0.0
     property double maxSpeed: 240.0
     property double minRPM: 0.0
     property double maxRPM: 8000.0
     property var    carModes: ["Esportivo", "Fora de Estrada", "Ergonomico", "Ninguem liga","oi"]
     property real   carMode: 0
     property string ip:"127.0.0.1"
     property string ipSend:"127.0.0.1"
     property int port: 25000 //8001
     property int port2: 8001
     //Cria a classe udpSocketSend no qml baseado na classe definida nos arquivos .h e .cpp
     /*Image {
             anchors.centerIn: parent
             source: "Images/Certidao.png"   // caminho absoluto
             width: 200
             height: 200
             fillMode: Image.PreserveAspectFit

         }
     */
     UdpSocketSend{
         id: udpSocketSend
     }

     // //Cria o componente de texto do modo atual do carro
     // Text {
     //     id: carModeText
     //     anchors.centerIn: gearLabelValue
     //     anchors.verticalCenterOffset: -170
     //     font.pixelSize: 24
     //     color: "#ffffff"
     //     text: carModes[carMode]
     //     font.bold: true
     // }
     //Cria botao para troca de modo do carro
     Button{
         id: button
         width: 50
         height: 50
         x: 100
         y:10
         background: Rectangle {
                  id: buttonBackground
                  radius: 5
                  color: "#eeeeee"
         }
         Text {
                  id: buttonText
                  anchors.centerIn: parent
                  text: "Km / \n RPM"
                  horizontalAlignment: Text.AlignHCenter
                  verticalAlignment: Text.AlignVCenter
                  font.pixelSize: 12
                  font.bold: true
         }
         onPressed: {
                  buttonBackground.color = "#888888";
         }
         onReleased: {
                  buttonBackground.color = "#ffffff";
         }
         onClicked: {
                  if(carMode == carModes.length - 1){
                           carMode = 0;
                  }
                  else{
                           carMode += 1;
                  }
                  udpSocketSend.SendMessage(carMode, ipSend, port);

         }
         // anchors.centerIn: carModeText
         // anchors.verticalCenterOffset: 85
     }
     Button{
         id: buttonADAS
         width: 50
         height: 50
         x: 100
         y:70
         background: Rectangle {
                  id: buttonBackgroundADAS
                  radius: 5
                  color: "#eeeeee"
         }
         Text {
                  id: buttonTextADAS
                  anchors.centerIn: parent
                  text: "ADAS"
                  horizontalAlignment: Text.AlignHCenter
                  verticalAlignment: Text.AlignVCenter
                  font.pixelSize: 12
                  font.bold: true
         }
         onPressed: {
                  buttonBackgroundADAS.color = "#888888";
         }
         onReleased: {
                  buttonBackgroundADAS.color = "#ffffff";
         }
         onClicked: {
                  if(carMode == carModes.length - 1){
                           carMode = 0;
                  }
                  else{
                           carMode += 1;
                  }
                  udpSocketSend.SendMessage(carMode, ipSend, port2);

         }
         // anchors.centerIn: carModeText
         // anchors.verticalCenterOffset: 200
     }
     //Cria componente visual para o velocimetro analogico
     //PS: Implementar a graduacao no velocimetro e no tacometro
     /*
     // desenhar graduações
         var numTicks = 13; // de 0 a 240 (a cada 20)
                  for (var i = 0; i < numTicks; i++) {
                           var angle = Math.PI * 0.75 + (i / (numTicks - 1)) * Math.PI * 1.5;
                           var x1 = centerX + Math.cos(angle) * (radius - 10);
                           var y1 = centerY + Math.sin(angle) * (radius - 10);
                           var x2 = centerX + Math.cos(angle) * (radius - 30);
                           var y2 = centerY + Math.sin(angle) * (radius - 30);

                           ctx.beginPath();
                           ctx.moveTo(x1, y1);
                           ctx.lineTo(x2, y2);
                           ctx.lineWidth = 3;
                           ctx.strokeStyle = "white";
                           ctx.stroke();

                           // desenhar números
                           var label = i * 20;
                           var lx = centerX + Math.cos(angle) * (radius - 45);
                           var ly = centerY + Math.sin(angle) * (radius - 45);
                           ctx.fillStyle = "white";
                           ctx.font = "14px Arial";
                           ctx.textAlign = "center";
                           ctx.textBaseline = "middle";
                           ctx.fillText(label.toString(), lx, ly);
                  }
         }
     */
     // Rectangle{
     //     id: gaugeSpeed
     //     width: 300
     //     height: 300
     //     radius: width / 2
     //     color: "#eeeeee"
     //     anchors.centerIn: speedValue
     //     anchors.verticalCenterOffset: -120
     //     Canvas {
     //         id: dialSpeed
     //         anchors.fill: parent
     //         onPaint: {
     //             var ctx = getContext("2d");
     //             ctx.reset();
     //             var centerX = (width / 2);
     //             var centerY = (height / 2);
     //             var radius = Math.min(width, height) / 2 - 4;

     //             // fundo
     //             ctx.beginPath();
     //             ctx.arc(centerX, centerY, radius, 0, 2 * Math.PI);
     //             ctx.fillStyle = "#000000";
     //             ctx.fill();

     //             // ponteiro
     //             var angle = (speed - minSpeed) / (maxSpeed - minSpeed) * Math.PI * 1.5 + Math.PI * 0.75;

     //             var pointerLength = radius * 0.8;
     //             var x = centerX + Math.cos(angle) * pointerLength;
     //             var y = centerY + Math.sin(angle) * pointerLength;

     //             ctx.beginPath();
     //             ctx.moveTo(centerX, centerY);
     //             ctx.lineTo(x, y);
     //             ctx.lineWidth = 3;
     //             ctx.strokeStyle = "red";
     //             ctx.stroke();
     //        }
     //    }

     // }
     // //Cria componente visual para o tacometro analogico
     // Rectangle{
     //     id: gaugeRPM
     //     width: 300
     //     height: 300
     //     radius: width / 2
     //     color: "#eeeeee"
     //     anchors.centerIn: rpmValue
     //     anchors.verticalCenterOffset: -120
     //     Canvas {
     //         id: dialRPM
     //         anchors.fill: parent
     //         onPaint: {
     //             var ctx = getContext("2d");
     //             ctx.reset();
     //             var centerX = (width / 2);
     //             var centerY = (height / 2);
     //             var radius = Math.min(width, height) / 2 - 4;

     //             // fundo
     //             ctx.beginPath();
     //             ctx.arc(centerX, centerY, radius, 0, 2 * Math.PI);
     //             ctx.fillStyle = "#000000";
     //             ctx.fill();

     //             // ponteiro
     //             var angle = (rpm - minRPM) / (maxRPM - minRPM) * Math.PI * 1.5 + Math.PI * 0.75;

     //             var pointerLength = radius * 0.8;
     //             var x = centerX + Math.cos(angle) * pointerLength;
     //             var y = centerY + Math.sin(angle) * pointerLength;

     //             ctx.beginPath();
     //             ctx.moveTo(centerX, centerY);
     //             ctx.lineTo(x, y);
     //             ctx.lineWidth = 3;
     //             ctx.strokeStyle = "red";
     //             ctx.stroke();
     //        }
     //    }

    //  }
    //  onSpeedChanged: dialSpeed.requestPaint()
    //  onRpmChanged: dialRPM.requestPaint()
    // //cria componente de texto e passa o valor da variável “gear” para o componente//
    //  Text {
    //     // valor marcha
    //      id: gearLabelValue
    //      x: 360
    //      y: 150
    //      width: 80
    //      height: 80
    //      color: "#ffffff"
    //      text: gear
    //      z: 2
    //      verticalAlignment: Text.AlignVCenter
    //      horizontalAlignment: Text.AlignHCenter
    //      font.bold: true
    //      font.pixelSize: 60
    //  }

    // //cria componente de texto e passa o valor da variável “longitudinal_acceleration” para o componente//
    //  Text {//texto acel. long
    //      id: longAcc
    //      x: 360
    //      y: 236
    //      width: 80
    //      height: 40
    //      color: "#ffffff"
    //      text: longitudinal_acceleration.valueOf().toFixed(2)
    //      verticalAlignment: Text.AlignVCenter
    //      font.pixelSize: 30
    //      font.bold: true
    //      horizontalAlignment: Text.AlignHCenter
    //  }

    // //cria componente de texto e passa o valor da variável “lateral_acceleration” para o componente//
    //  Text {
    //      //texto acel. horiz
    //      id: latAcc
    //      x: 467
    //      y: 335
    //      width: 80
    //      height: 40
    //      color: "#ffffff"
    //      text: lateral_acceleration.valueOf().toFixed(2)
    //      verticalAlignment: Text.AlignVCenter
    //      font.pixelSize: 30
    //      font.bold: true
    //      horizontalAlignment: Text.AlignHCenter
    //  }

    // //cria componente de texto com "RPM " para o componente//
    //  Text {
    //      //texto RPM
    //      id: rpmLabel
    //      x: 120
    //      y: 260
    //      width: 140
    //      height: 30
    //      color: "#ffffff"
    //      text: qsTr("RPM")
    //      verticalAlignment: Text.AlignVCenter
    //      horizontalAlignment: Text.AlignHCenter
    //      font.bold: true
    //      font.pixelSize: 20
    //  }

    // //cria componente de texto e passa o valor da variável “rpm” para o componente//
    //  Text {
    //      // Digital RPM
    //      id: rpmValue
    //      anchors.centerIn: rpmLabel
    //      anchors.verticalCenterOffset: 35
    //      width: 70
    //      height: 50
    //      color: "#ffffff"
    //      text: rpm.valueOf().toFixed(0)
    //      verticalAlignment: Text.AlignVCenter
    //      horizontalAlignment: Text.AlignHCenter
    //      font.bold: true
    //      font.pixelSize: 40
    //  }

    // //cria componente de texto com "km/h" para o componente//
    //  Text {
    //      //texto km/h
    //      id: speedLabel
    //      x: 575
    //      y: 260
    //      width: 70
    //      height: 30
    //      color: "#ffffff"
    //      text: qsTr("Km/h")
    //      verticalAlignment: Text.AlignVCenter
    //      horizontalAlignment: Text.AlignHCenter
    //      font.bold: true
    //      font.pixelSize: 20
    //  }

    // //cria componente de texto e passa o valor da variável “speed” para o componente//
    //  Text {
    //      // digital KM/h
    //      id: speedValue
    //      anchors.centerIn: speedLabel
    //      anchors.verticalCenterOffset: 35
    //      width: 100
    //      height: 50
    //      color: "#ffffff"
    //     // text: speed
    //      text: speed.valueOf().toFixed(0)
    //      verticalAlignment: Text.AlignVCenter
    //      horizontalAlignment: Text.AlignHCenter
    //      font.bold: true
    //      font.pixelSize: 40
    //  }

    // //cria componente de texto e passa o valor da variável “brake_pedal” para o componente//
    //  Text {
    //      id: brakeValue
    //      x: 250
    //      y: 0
    //      width: 80
    //      height: 40
    //      color: "#ffffff"
    //      text: brake_pedal.valueOf().toFixed(0)
    //      horizontalAlignment: Text.AlignHCenter
    //      font.bold: true
    //      verticalAlignment: Text.AlignVCenter
    //      font.pixelSize: 30
    //  }
    // //cria componente de texto e passa o valor da variável “throttle_pedal” para o componente//
    //  Text {
    //      id: throttleValue
    //      x: 470
    //      y: 0
    //      width: 80
    //      height: 40
    //      color: "#ffffff"
    //      text: throttle_pedal.valueOf().toFixed(0)
    //      horizontalAlignment: Text.AlignHCenter
    //      font.bold: true
    //      verticalAlignment: Text.AlignVCenter
    //      font.pixelSize: 30
    //  }

    // //cria componente circular de tamanho 150//
    //  Rectangle {
    //      id: rectangle
    //      x: 325
    //      y: 282
    //      width: 150
    //      height: width
    //      color: "black"
    //      border.color: "gray"
    //      border.width: 2
    //      radius: width / 2
    //  }

    // //cria componente circular de tamanho 100//
    //  Rectangle {
    //      id: rectangle2
    //      x: 350
    //      y: 307
    //      width: 100
    //      height: width
    //      color: "black"
    //      radius: width / 2
    //      border.color: "gray"
    //      border.width: 2
    //  }

    // //cria componente circular de tamanho 50//
    //  Rectangle {
    //      id: rectangle3
    //      x: 375
    //      y: 332
    //      width: 50
    //      height: width
    //      color: "black"
    //      radius: width / 2
    //      border.color: "gray"
    //      border.width: 2
    //  }

    // //cria componente de circular que simboliza a bolinha vermelha da força g onde suas posições são alteradas
    //  Rectangle {
    //      id: rectangle4
    //      x: ((-1 * 100 * lateral_acceleration) * (75 / 150) * cosine) + 388
    //      y: ((-1 * -100 * longitudinal_acceleration) * (75 / 150) * sine) + 345
    //      width: 24
    //      height: width
    //      color: "red"
    //      radius: width / 2
    //      border.color: "red"
    //      border.width: 2
    //  }
     //Cria o componente de input de texto para o IP
     Rectangle{
         id: ipRectangleText
         // anchors.centerIn: rpmLabel
         // anchors.verticalCenterOffset: 100
         width: 100
         height: 20
         x: 75
         y:140
         visible: true
              TextInput{
                  id: ipdefineText
                  text: ipSend
                  color:"black"
                  font.bold: true
                  anchors.centerIn: ipRectangleText
                  onAccepted: {
                           ipSend = text
                  }
              }
     }
     // Text {
     //     //texto IP
     //     id: ipLabel
     //     x: 10
     //     y: 160
     //     width: 70
     //     height: 20
     //     color: "#ffffff"
     //     text: qsTr("IP de Destino: ")
     //     anchors.centerIn: ipRectangleText
     //     // anchors.horizontalCenterOffset: -122
     //     // anchors.verticalCenterOffset: 4
     //     font.bold: true
     //     font.pixelSize: 16
     // }
     Rectangle{
         id: ipRectangleTextUser
         // anchors.centerIn: rpmLabel
         // anchors.verticalCenterOffset: 150
         x: 75
         y: 180
         width: 100
         height: 20
         visible: true
              TextInput{
                  id: ipdefineTextUser
                  text: ip
                  color:"black"
                  font.bold: true
                  anchors.centerIn: ipRectangleTextUser
                  onAccepted: {
                           ip  = text
                           properties.ip = text
                  }
              }
     }
     // Text {
     //     //texto IP
     //     id: ipLabelUser
     //     x: 10
     //     y: 200
     //     width: 70
     //     height: 30
     //     color: "#ffffff"
     //     text: qsTr("IP do Dispositivo: ")
     //     anchors.centerIn: ipRectangleTextUser
     //     anchors.horizontalCenterOffset: -150
     //     anchors.verticalCenterOffset: 4
     //     font.bold: true
     //     font.pixelSize: 16
     // }
     /*
     //Exemplo de como inserir imagens
     //PS: lembrar de adicionar no CMakeList.txt tambem!
     Image {
             source: "Images/Certidao.png"   // caminho absoluto
             width: 200
             height: 200
             x: 200
             y: 200
             fillMode: Image.PreserveAspectFit
         }
      */
}

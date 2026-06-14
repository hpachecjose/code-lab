function WhatsAppChannel(){ return console.log("WhatsApp Channel"); }
function EmailChannel(){ return "Email Channel"; }
function QRCodeChannel(){ return "QR Code Channel"; }

// Criar WhatsAppChannel, EmailChannel, QRCodeChannel, etc.
class ChannelFactory {
  createChannel(type) {
    switch(type) {
      case 'WHATSAPP': return new WhatsAppChannel();
      case 'EMAIL': return new EmailChannel();
      case 'QR_CODE': return new QRCodeChannel();
    }
  }
}
 
var channel = new ChannelFactory();
console.log(channel.createChannel('WHATSAPP'));

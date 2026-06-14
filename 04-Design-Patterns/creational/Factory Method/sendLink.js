// Interface Produto: Canal de Envio
class LinkChannel {
  sendLink(link) {
    throw new Error("Método sendLink() deve ser implementado.");
  }
}

// Produtos Concretos
class WhatsAppChannel extends LinkChannel {
  constructor(data) {
    super();
    this.data = data;
  }
  sendLink(link) {
    console.log(`Enviando link via WhatsApp para ${this.data.phone}: ${link}`);
    // lógica de envio por WhatsApp aqui
  }
}

class EmailChannel extends LinkChannel {
  constructor(data) {
    super();
    this.data = data;
  }
  sendLink(link) {
    console.log(`Enviando link via Email para ${this.data.email}: ${link}`);
    // lógica de envio por email aqui
  }
}

class QRCodeChannel extends LinkChannel {
  constructor(data) {
    super();
    this.data = data;
  }
  sendLink(link) {
    console.log(`Gerando QR Code com o link: ${link}`);
    // lógica para gerar QR Code aqui
  }
}

// Criador (Creator) com método fábrica
class ChannelFactory {
  static createChannel(type, data) {
    switch (type) {
      case 'WHATSAPP':
        return new WhatsAppChannel(data);
      case 'EMAIL':
        return new EmailChannel(data);
      case 'QRCODE':
        return new QRCodeChannel(data);
      default:
        throw new Error("Tipo de canal desconhecido.");
    }
  }
}

// Exemplo de uso cliente
function enviarLinkParaCliente(type, data, link) {
  const channel = ChannelFactory.createChannel(type, data);
  channel.sendLink(link);
}

// Testando
const link = "https://opinapp.com/feedback/form123";

enviarLinkParaCliente('WHATSAPP', { phone: "+5511999999999" }, link);
enviarLinkParaCliente('EMAIL', { email: "cliente@example.com" }, link);
enviarLinkParaCliente('QRCODE', {}, link);

function doPost(e) {
  try {

    // ID da sua planilha
    var ID_PLANILHA = "16Wr6wfbfu3buzupunTqSOW2Ll9AK6uonGPuIz_Dufic";

    // Abre a planilha pelo ID
    var planilha = SpreadsheetApp.openById(ID_PLANILHA);
    var aba = planilha.getSheetByName("Dados");

    // Converte o JSON recebido
    var dados = JSON.parse(e.postData.contents);

    // Monta a linha completa
    var linha = [
      dados.data || "",
      dados.hora || "",
      Number(dados.temperatura || 0),
      Number(dados.umidadeSolo || 0),
      Number(dados.luminosidade || 0),
      dados.bomba || "",
      dados.ventilador || "",
      dados.alerta1 || "",
      dados.alerta2 || "",
      dados.alerta3 || ""
    ];

    // Grava na próxima linha disponível
    aba.getRange(aba.getLastRow() + 1, 1, 1, linha.length).setValues([linha]);

    return ContentService
      .createTextOutput("OK")
      .setMimeType(ContentService.MimeType.TEXT);

  } catch (erro) {

    return ContentService
      .createTextOutput("ERRO: " + erro.toString())
      .setMimeType(ContentService.MimeType.TEXT);
  }
}
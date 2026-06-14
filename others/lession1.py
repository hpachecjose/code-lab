def realizar_operacao(operacao, **kwargs):
    operacao.realizar(**kwargs)


    transferencia= Transferencia()
    realizar_operacao(
        transferencia,
        conta_origem='13484-8',
        conta_destino = '278373-8',
        valor=10000
    )

    deposito = Deposito()
    realiza_operacao(
    deposito,
    conta_destino='85296-3',
    valor=10000
    )
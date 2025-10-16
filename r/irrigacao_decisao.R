
# Análise opcional em R — define metas e recomendação
suppressPackageStartupMessages({
  library(tidyverse)
})

path_csv <- file.path("..","data","sensor_samples.csv")
df <- read_csv(path_csv, show_col_types = FALSE)

m <- glm(irrigar ~ umidade + ph, data=df, family=binomial())
hum_seq <- seq(25, 60, by=1)
pred <- tibble(umidade=hum_seq, ph=6.6) %>% mutate(p = predict(m, newdata=cur_data(), type="response"))
hum_min_opt <- hum_seq[which(pred$p > 0.5)[1]]
if (is.na(hum_min_opt)) hum_min_opt <- 40

phmin <- 6.0; phmax <- 7.2
cat(sprintf("Sugerido: TARGETHUM=%d ; PHMIN=%.1f ; PHMAX=%.1f
", hum_min_opt, phmin, phmax))

umidade_atual <- 35; ph_atual <- 6.8
p_now <- predict(m, newdata=tibble(umidade=umidade_atual, ph=ph_atual), type="response")
cat(sprintf("Probabilidade de irrigar agora: %.2f
", p_now))
if (p_now > 0.5) cat("Recomendacao: LIGAR a irrigacao.
") else cat("Recomendacao: NAO ligar a irrigacao.
")

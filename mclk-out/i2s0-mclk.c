#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/clk.h>
#include <linux/of.h>

static void i2s0_mclk_disable(void *data)
{
    struct clk *clk = data;

    clk_disable_unprepare(clk);
}

static int i2s0_mclk_probe(struct platform_device *pdev)
{
    struct clk *clk;
    int ret;

    clk = devm_clk_get(&pdev->dev, "mclk");
    if (IS_ERR(clk))
        return dev_err_probe(&pdev->dev, PTR_ERR(clk),
                             "failed to get MCLK output clock\n");

    ret = clk_prepare_enable(clk);
    if (ret)
        return dev_err_probe(&pdev->dev, ret,
                             "failed to enable MCLK output clock\n");

    ret = devm_add_action_or_reset(&pdev->dev,
                                   i2s0_mclk_disable, clk);
    if (ret)
        return ret;

    dev_info(&pdev->dev, "I2S0 MCLK output enabled, rate: %lu Hz\n",
             clk_get_rate(clk));

    return 0;
}

static const struct of_device_id i2s0_mclk_of_match[] = {
    { .compatible = "rockpi,mclk0-out" },
    { }
};
MODULE_DEVICE_TABLE(of, i2s0_mclk_of_match);

static struct platform_driver i2s0_mclk_driver = {
    .probe = i2s0_mclk_probe,
    .driver = {
        .name = "rockpi-i2s0-mclk",
        .of_match_table = i2s0_mclk_of_match,
    },
};

module_platform_driver(i2s0_mclk_driver);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("ROCK Pi S I2S0 MCLK output enable");
